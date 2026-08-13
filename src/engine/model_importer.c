#include "model_importer.h"
#include <cgltf.h>
#include <string.h>
#include "engine_utils.h"
#include "global_data.h"
#include "renderer.h"
#include "node.h"
#include "animation.h"

// Описание одного атрибута после упаковки в interleaved VBO
typedef struct {
    int      attrib_index;   // location в шейдере
    int      component_count;
    GLenum   gl_type;
    GLboolean normalized;
    size_t   offset;         // байтовое смещение внутри stride
    int      is_integer;     // использовать glVertexAttribIPointer
} packed_attrib_t;

// Маппинг cgltf_attribute_type -> shader location
static int attrib_type_to_location(cgltf_attribute_type type) {
    switch (type) {
        case cgltf_attribute_type_position: return 0;
        case cgltf_attribute_type_normal:   return 1;
        case cgltf_attribute_type_texcoord: return 2;
        case cgltf_attribute_type_joints:   return 3;
        case cgltf_attribute_type_weights:  return 4;
        case cgltf_attribute_type_tangent:  return 5;
        case cgltf_attribute_type_color:    return 6;
        default:                            return -1;
    }
}

// Количество компонентов для cgltf_type
static int cgltf_type_component_count(cgltf_type type) {
    switch (type) {
        case cgltf_type_scalar: return 1;
        case cgltf_type_vec2:   return 2;
        case cgltf_type_vec3:   return 3;
        case cgltf_type_vec4:   return 4;
        case cgltf_type_mat2:   return 4;
        case cgltf_type_mat3:   return 9;
        case cgltf_type_mat4:   return 16;
        default:                return 0;
    }
}

// component_type -> GL тип + размер в байтах
static GLenum cgltf_component_to_gl_type(cgltf_component_type ct) {
    switch (ct) {
        case cgltf_component_type_r_8:   return GL_BYTE;
        case cgltf_component_type_r_8u:  return GL_UNSIGNED_BYTE;
        case cgltf_component_type_r_16:  return GL_SHORT;
        case cgltf_component_type_r_16u: return GL_UNSIGNED_SHORT;
        case cgltf_component_type_r_32u: return GL_UNSIGNED_INT;
        case cgltf_component_type_r_32f: return GL_FLOAT;
        default:                         return GL_FLOAT;
    }
}

static size_t gl_type_size(GLenum type) {
    switch (type) {
        case GL_BYTE:           return 1;
        case GL_UNSIGNED_BYTE:  return 1;
        case GL_SHORT:          return 2;
        case GL_UNSIGNED_SHORT: return 2;
        case GL_UNSIGNED_INT:   return 4;
        case GL_FLOAT:          return 4;
        default:                return 4;
    }
}

// Является ли тип целочисленным (для glVertexAttribIPointer)
static int gl_type_is_integer(GLenum type) {
    return type == GL_BYTE
        || type == GL_UNSIGNED_BYTE
        || type == GL_SHORT
        || type == GL_UNSIGNED_SHORT
        || type == GL_UNSIGNED_INT;
}

int nodes_counter = 0;

mesh* load_mesh_from_node(cgltf_node* gltfnode, mat4 world_matrix) {
    cgltf_mesh* gltf_mesh = gltfnode->mesh;
    cgltf_primitive* primitive = gltf_mesh->primitives;

    if (primitive->type != cgltf_primitive_type_triangles) {
        return NULL;
    }

    int attrib_count = primitive->attributes_count;
    size_t stride = 0;
    packed_attrib_t* attribs = calloc(attrib_count, sizeof(packed_attrib_t));

    for (int a = 0; a < attrib_count; a++) {
        cgltf_attribute* attr = primitive->attributes + a;
        cgltf_accessor* accessor = attr->data;

        int    location  = attrib_type_to_location(attr->type);
        int    comp_cnt  = cgltf_type_component_count(accessor->type);
        GLenum gl_type   = cgltf_component_to_gl_type(accessor->component_type);
        size_t comp_size = gl_type_size(gl_type);

        attribs[a].attrib_index    = location;
        attribs[a].component_count = comp_cnt;
        attribs[a].gl_type         = gl_type;
        attribs[a].normalized      = accessor->normalized ? GL_TRUE : GL_FALSE;
        attribs[a].offset          = stride;
        attribs[a].is_integer      = gl_type_is_integer(gl_type) && !accessor->normalized;

        stride += comp_cnt * comp_size;
    }

    size_t vertex_count = primitive->attributes[0].data->count;
    uint8_t* vbo_data   = malloc(vertex_count * stride);

    for (int a = 0; a < attrib_count; a++) {
        cgltf_accessor* accessor  = primitive->attributes[a].data;
        int             comp_cnt  = attribs[a].component_count;
        size_t          comp_size = gl_type_size(attribs[a].gl_type);
        size_t          attr_size = comp_cnt * comp_size;

        for (size_t i = 0; i < vertex_count; i++) {
            uint8_t* dst = vbo_data + i * stride + attribs[a].offset;

            // cgltf_accessor_read_float нормализует данные и обрабатывает stride/offset
            // Для float-совместимых атрибутов используем его
            if (attribs[a].gl_type == GL_FLOAT || accessor->normalized) {
                float tmp[16] = {0};
                cgltf_accessor_read_float(accessor, i, tmp, comp_cnt);
                memcpy(dst, tmp, attr_size);
            } else {
                // Для целочисленных (joints) читаем как uint и усекаем до нужного типа
                cgltf_uint tmp[4] = {0};
                cgltf_accessor_read_uint(accessor, i, tmp, comp_cnt);
                for (int c = 0; c < comp_cnt; c++) {
                    uint8_t* cdst = dst + c * comp_size;
                    memcpy(cdst, &tmp[c], comp_size);
                }
            }
        }
    }

    char* name = decode_unicode_escapes_parse(gltf_mesh->name);
    wprintf(L"ID: %d ", nodes_counter);
    print_utf8(name);

    mesh* renderer = meshes + meshes_count;
    renderer->name = name;
    renderer->id = nodes_counter;
    renderer->vao = 0;
    renderer->vbo = 0;
    renderer->ebo = 0;
    renderer->type = gl_render_type_mesh;
    glm_mat4_copy(world_matrix, renderer->world_matrix);
    meshes_count++;
    nodes_counter++;

    glGenVertexArrays(1, &renderer->vao);
    glBindVertexArray(renderer->vao);

    glGenBuffers(1, &renderer->vbo);
    glBindBuffer(GL_ARRAY_BUFFER, renderer->vbo);
    glBufferData(GL_ARRAY_BUFFER, vertex_count * stride, vbo_data, GL_STATIC_DRAW);
    free(vbo_data);

    cgltf_accessor* indices = primitive->indices;
    void* index_data = (char*)indices->buffer_view->buffer->data
                            + indices->buffer_view->offset
                            + indices->offset;
    renderer->indices_type = cgltf_component_to_gl_type(indices->component_type);

    glGenBuffers(1, &renderer->ebo);
    glBindBuffer(GL_ELEMENT_ARRAY_BUFFER, renderer->ebo);
    glBufferData(GL_ELEMENT_ARRAY_BUFFER, indices->count * gl_type_size(indices->component_type), index_data, GL_STATIC_DRAW);
    renderer->indices_count = indices->count;

    // glVertexAttribPointer по метаданным
    for (int a = 0; a < attrib_count; a++) {
        if (attribs[a].attrib_index < 0) continue; // неизвестный атрибут — пропускаем

        GLuint loc = (GLuint)attribs[a].attrib_index;
        if (attribs[a].is_integer) {
            glVertexAttribIPointer(loc,
                attribs[a].component_count,
                attribs[a].gl_type,
                (GLsizei)stride,
                (void*)attribs[a].offset);
        } else {
            glVertexAttribPointer(loc,
                attribs[a].component_count,
                attribs[a].gl_type,
                attribs[a].normalized,
                (GLsizei)stride,
                (void*)attribs[a].offset);
        }
        glEnableVertexAttribArray(loc);
    }
    free(attribs);
    return renderer;
}

void traverse(cgltf_node* gltfnode, mat4 parent_transform, node* gl_node) {
    mat4 local;
    cgltf_node_transform_local(gltfnode, (float*)local);  // TRS -> matrix

    mat4 world;
    glm_mat4_mul(parent_transform, local, world);

    if (gltfnode->mesh) {
        gl_node->mesh = load_mesh_from_node(gltfnode, world);
    }

    if (gltfnode->children == NULL || gltfnode->children_count == 0) {
        gl_node->children_nodes = NULL;
        gl_node->children_nodes_count = 0;
        return;
    }

    gl_node->children_nodes = malloc(sizeof(node) * gltfnode->children_count);
    gl_node->children_nodes_count = gltfnode->children_count;
    for (cgltf_size i = 0; i < gltfnode->children_count; i++) {
        node* child_gl_node = gl_node->children_nodes + i;

        child_gl_node->mesh = NULL;
        child_gl_node->children_nodes = NULL;
        child_gl_node->children_nodes_count = 0;

        //wprintf(L"Выделяем чилд: %d.\n", i);
        traverse(gltfnode->children[i], world, child_gl_node);
    }
}

int load_model(char* model_path) {
    cgltf_data* data = NULL;
    cgltf_options options = {0};
    cgltf_result result;
    result = cgltf_parse_file(&options, model_path, &data);
    if (result != cgltf_result_success) return -1;
    result = cgltf_load_buffers(&options, data, model_path);
    if (result != cgltf_result_success) return -2;

    mat4 identity = GLM_MAT4_IDENTITY_INIT;
    for (cgltf_size i = 0; i < data->scene->nodes_count; i++) {
        node* gl_node = root_nodes + root_nodes_count;
        root_nodes_count++;

        gl_node->mesh = NULL;
        gl_node->children_nodes = NULL;
        gl_node->children_nodes_count = 0;

        //wprintf(L"Выделяем рут: %d.\n", i);
        traverse(data->scene->nodes[i], identity, gl_node);
    }

    cgltf_free(data);
    return 0;
}

















































//     #include "model_importer.h"
// #include <cgltf.h>
// #include "global_data.h"

// int load_model(char* model_path) {
//     cgltf_data* data;

//     cgltf_options options = {0};
//     cgltf_result result = cgltf_parse_file(&options, model_path, &data);
//     if (result != cgltf_result_success) {
//         return -1;
//     }
//     result = cgltf_load_buffers(&options, data, model_path);
//     if (result != cgltf_result_success) {
//         return -2;
//     }

//     // max_anim_time = get_animation_duration(data->animations + 1);
//     // u_joint_matrix = malloc(sizeof(mat4) * data->skins->joints_count);
//     // bone_quat_anim = malloc(sizeof(versor) * data->skins->joints_count);
//     // bone_pos_anim = malloc(sizeof(vec3) * data->skins->joints_count);

//     for (int m = 0; m < data->meshes_count; m++) {
//         cgltf_mesh* mesh = data->meshes + m;
//         cgltf_primitive* primitive = mesh->primitives;
        
//         wchar_t* mesh_name = char_to_wchar(mesh->name);
//         wprintf(L"MESH AAAAAA: %s.\n", mesh_name);
//         if (strcmp(mesh->name, "PlayerMesh") != 0)
//         {
//             free(mesh_name);
//             continue;
//         }
//         free(mesh_name);

//         // const char* str2_escaped = "\\u041f\\u043e\\u043d\\u0438";
//         // if (strcmp(mesh->name, str2_escaped) != 0) continue;
        
//         if (primitive->type != cgltf_primitive_type_triangles) continue;
//         gl_renderer* renderer = (renderers + renderers_count);
//         renderers_count++;
//         renderer->instances_count = 1;
//         renderer->combined_vbo = NULL;
//         renderer->ubo_ssbo = 0;
//         renderer->ubuffer_data_size = sizeof(mat4) * 1 * 17;
//         renderer->ubuffer_data = (vec4*)malloc(renderer->ubuffer_data_size);
//         renderer->type = gl_render_type_static_mesh;
//         renderer->indices_type = GL_UNSIGNED_SHORT;
//         renderer->material = skin_mat;
//         glm_vec3_zero(renderer->position);
//         glm_vec3_zero(renderer->rotation);
//         glm_mat4_identity(renderer->ubuffer_data);
        
//         glGenVertexArrays(1, &(renderer->vao));
//         glBindVertexArray(renderer->vao);
        
//         size_t position_size = (mesh->primitives->attributes + 0)->data->buffer_view->size;
//         size_t normal_size = (mesh->primitives->attributes + 1)->data->buffer_view->size;
//         size_t texcoord_size = (mesh->primitives->attributes + 2)->data->buffer_view->size;
//         size_t joints_size = (mesh->primitives->attributes + 3)->data->buffer_view->size;
//         size_t weights_size = (mesh->primitives->attributes + 4)->data->buffer_view->size;
        
//         renderer->combined_vbo = malloc(position_size + normal_size + texcoord_size + joints_size + weights_size);
        
//         cgltf_accessor* indices = mesh->primitives->indices;
//         cgltf_accessor* pos_accessor = (mesh->primitives->attributes + 0)->data;
//         cgltf_accessor* nrm_accessor = (mesh->primitives->attributes + 1)->data;
//         cgltf_accessor* uv_accessor = (mesh->primitives->attributes + 2)->data;
//         cgltf_accessor* joint_accessor = (mesh->primitives->attributes + 3)->data;
//         cgltf_accessor* weight_accessor = (mesh->primitives->attributes + 4)->data;

//         float* pos_data = (float*)((char*)pos_accessor->buffer_view->buffer->data + pos_accessor->buffer_view->offset);
//         float* nrm_data = (float*)((char*)nrm_accessor->buffer_view->buffer->data + nrm_accessor->buffer_view->offset);
//         float* uv_data  = (float*)((char*)uv_accessor->buffer_view->buffer->data  + uv_accessor->buffer_view->offset);
//         float* joint_data  = (float*)((char*)joint_accessor->buffer_view->buffer->data  + joint_accessor->buffer_view->offset);
//         float* weight_data  = (float*)((char*)weight_accessor->buffer_view->buffer->data  + weight_accessor->buffer_view->offset);

//         size_t vertex_count = pos_accessor->count;
//         size_t stride = 3 + 3 + 2 + 1 + 4;

//         for (size_t i = 0; i < vertex_count; i++) {
//             size_t dst = i * stride;

//             // Позиция: 3 float
//             renderer->combined_vbo[dst + 0] = pos_data[i * 3 + 0];
//             renderer->combined_vbo[dst + 1] = pos_data[i * 3 + 1];
//             renderer->combined_vbo[dst + 2] = pos_data[i * 3 + 2];

//             // Нормаль: 3 float
//             renderer->combined_vbo[dst + 3] = nrm_data[i * 3 + 0];
//             renderer->combined_vbo[dst + 4] = nrm_data[i * 3 + 1];
//             renderer->combined_vbo[dst + 5] = nrm_data[i * 3 + 2];

//             // Текстурные координаты: 2 float
//             renderer->combined_vbo[dst + 6] = uv_data[i * 2 + 0];
//             renderer->combined_vbo[dst + 7] = uv_data[i * 2 + 1];

//             // Индексы костей: 1 int
//             renderer->combined_vbo[dst + 8] = joint_data[i];

//             // Веса: 4 float
//             renderer->combined_vbo[dst + 9] = weight_data[i * 4 + 0];
//             renderer->combined_vbo[dst + 10] = weight_data[i * 4 + 1];
//             renderer->combined_vbo[dst + 11] = weight_data[i * 4 + 2];
//             renderer->combined_vbo[dst + 12] = weight_data[i * 4 + 3];
//         }

//         glGenBuffers(1, &(renderer->vbo));
//         glBindBuffer(GL_ARRAY_BUFFER, renderer->vbo);
//         glBufferData(GL_ARRAY_BUFFER, vertex_count * stride * sizeof(float), renderer->combined_vbo, GL_STATIC_DRAW);

//         // SSBO
//         glGenBuffers(1, &(renderer->ubo_ssbo));
//         glBindBuffer(GL_SHADER_STORAGE_BUFFER, renderer->ubo_ssbo);
//         glBufferData(GL_SHADER_STORAGE_BUFFER, 1 * 17 * sizeof(mat4), NULL, GL_DYNAMIC_DRAW);
//         glBindBufferBase(GL_SHADER_STORAGE_BUFFER, 0, renderer->ubo_ssbo);

//         void* index_data =
//             (char*)indices->buffer_view->buffer->data 
//             + indices->buffer_view->offset 
//             + indices->offset;

//         glGenBuffers(1, &(renderer->ebo));
//         glBindBuffer(GL_ELEMENT_ARRAY_BUFFER, renderer->ebo);
//         glBufferData(GL_ELEMENT_ARRAY_BUFFER, indices->count * sizeof(unsigned short), index_data, GL_STATIC_DRAW);
//         renderer->indices_count = indices->count;

//         // position
//         glVertexAttribPointer(0, 3, GL_FLOAT, GL_FALSE, stride * sizeof(float), (void*)0);
//         glEnableVertexAttribArray(0);

//         // normal
//         glVertexAttribPointer(1, 3, GL_FLOAT, GL_FALSE, stride * sizeof(float), (void*)(3 * sizeof(float)));
//         glEnableVertexAttribArray(1);

//         // texcoord
//         glVertexAttribPointer(2, 2, GL_FLOAT, GL_FALSE, stride * sizeof(float), (void*)(6 * sizeof(float)));
//         glEnableVertexAttribArray(2);

//         // joints
//         glVertexAttribIPointer(3, 4, GL_UNSIGNED_BYTE,  stride * sizeof(float), (void*)(8 * sizeof(float)));
//         glEnableVertexAttribArray(3);

//         // weights
//         glVertexAttribPointer(4, 4, GL_FLOAT, GL_FALSE, stride * sizeof(float), (void*)(9 * sizeof(float)));
//         glEnableVertexAttribArray(4);

//         renderer->location_0 = glGetUniformLocation(renderer->material, "tex");
//         renderer->location_1 = glGetUniformLocation(renderer->material, "m_projection");
//         renderer->location_2 = glGetUniformLocation(renderer->material, "m_view");
//         renderer->location_3 = glGetUniformLocation(renderer->material, "id");
//         wprintf(L"tex location: %d.\n", renderer->location_0);
//         wprintf(L"m_projection location: %d.\n", renderer->location_1);
//         wprintf(L"m_view location: %d.\n", renderer->location_2);
//         wprintf(L"id location: %d.\n", renderer->location_3);
//     }




















//     return 0;
// }




