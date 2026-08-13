#include "init.h"
#include <string.h>
#include "renderer.h"
#include "global_data.h"
#include "default_mesh.h"
#include "shader.h"
#include "texture.h"
#include "animation.h"
#include "engine_utils.h"


int init_grid() {
    if (create_shader_program(&grid_shader, "shaders/internal/grid.vert", "shaders/internal/grid.frag")) return -2;
    grid_mvp_location = glGetUniformLocation(grid_shader, "mvp");

    grid_mesh = malloc(sizeof(mesh));
    mesh* renderer = grid_mesh;
    renderer->vao = 0;
    renderer->vbo = 0;
    renderer->ebo = 0;
    renderer->type = gl_render_type_lines;
    renderer->indices_count = 50;
    renderer->indices_type = GL_UNSIGNED_INT;
    glm_mat4_identity(renderer->world_matrix);

    glGenVertexArrays(1, &(renderer->vao));
    glBindVertexArray(renderer->vao);

    glGenBuffers(1, &(renderer->vbo));
    glBindBuffer(GL_ARRAY_BUFFER, renderer->vbo);
    glBufferData(GL_ARRAY_BUFFER, sizeof(grid_vertices), grid_vertices, GL_STATIC_DRAW);

    glGenBuffers(1, &(renderer->ebo));
    glBindBuffer(GL_ELEMENT_ARRAY_BUFFER, renderer->ebo);
    glBufferData(GL_ELEMENT_ARRAY_BUFFER, sizeof(grid_indices), grid_indices, GL_STATIC_DRAW);

    // position
    glVertexAttribPointer(0, 3, GL_FLOAT, GL_FALSE, 6 * sizeof(float), (void*)0);
    glEnableVertexAttribArray(0);
    // color
    glVertexAttribPointer(1, 3, GL_FLOAT, GL_FALSE, 6 * sizeof(float), (void*)(3 * sizeof(float)));
    glEnableVertexAttribArray(1);
}


bool internal_inited = false;
int internal_init() {

    if (internal_inited) {
        wprintf(L"Already internal inited.");
        return -1;
    }
    internal_inited = true;

    shaders = malloc(sizeof(GLuint) * MAX_SHADERS_COUNT);
    shaders_count = 0;

    root_nodes = malloc(sizeof(node) * MAX_ROOT_NODES);
    root_nodes_count = 0;

    meshes = malloc(sizeof(mesh) * MAX_MESHES_COUNT);
    meshes_count = 0;

    textures = malloc(sizeof(GLuint) * MAX_TEXTURES_COUNT);
    textures_count = 0;

    font_textures = malloc(sizeof(GLuint) * MAX_FONT_TEXTURES_COUNT);
    font_textures_count = 0;

    glyphs = malloc(sizeof(glyph) * MAX_GLYPH_COUNT);
    glyphs_count = 0;

    init_grid();





    // if (!create_shader_program(&shader_font, "shaders/font.vert", "shaders/font.frag")) return 102;
    // if (!load_texture(&font_textures, "fonts/test_0.png", true)) return -1;
    // if (load_font("fonts/test.fnt") != 0) return -2;


    // renderer = (renderers + renderers_count);
    // renderers_count++;
    // renderer->material = default_mat;
    // renderer->combined_vbo = NULL;
    // renderer->instances_count = 1;
    // renderer->ubuffer_data = NULL;
    // renderer->ubuffer_data_size = 0;
    // renderer->ubo_ssbo = 0;
    // renderer->indices_type = GL_UNSIGNED_INT;
    // renderer->type = gl_render_type_static_mesh;
    // glm_vec3_zero(renderer->position);
    // glm_vec3_zero(renderer->rotation);
    // renderer->position[1] = 0.5f;
    // renderer->indices_count = 36;

    // glGenVertexArrays(1, &(renderer->vao));
    // glBindVertexArray(renderer->vao);

    // // UBO
    // // glGenBuffers(1, &(renderer->ubo_ssbo));
    // // glBindBuffer(GL_UNIFORM_BUFFER, renderer->ubo_ssbo);
    // // glBufferData(GL_UNIFORM_BUFFER, 32768 * sizeof(mat4), NULL, GL_DYNAMIC_DRAW);
    // // glBindBufferBase(GL_UNIFORM_BUFFER, 0, renderer->ubo_ssbo);

    // // SSBO
    // glGenBuffers(1, &(renderer->ubo_ssbo));
    // glBindBuffer(GL_SHADER_STORAGE_BUFFER, renderer->ubo_ssbo);
    // glBufferData(GL_SHADER_STORAGE_BUFFER, 17 * sizeof(mat4), NULL, GL_DYNAMIC_DRAW);
    // glBindBufferBase(GL_SHADER_STORAGE_BUFFER, 0, renderer->ubo_ssbo);

    // glGenBuffers(1, &(renderer->vbo));
    // glBindBuffer(GL_ARRAY_BUFFER, renderer->vbo);
    // glBufferData(GL_ARRAY_BUFFER, sizeof(cube_vertices), cube_vertices, GL_STATIC_DRAW);

    // glGenBuffers(1, &(renderer->ebo));
    // glBindBuffer(GL_ELEMENT_ARRAY_BUFFER, renderer->ebo);
    // glBufferData(GL_ELEMENT_ARRAY_BUFFER, sizeof(cube_indices), cube_indices, GL_STATIC_DRAW);

    // // position
    // glVertexAttribPointer(0, 3, GL_FLOAT, GL_FALSE, 8 * sizeof(float), (void*)0);
    // glEnableVertexAttribArray(0);

    // // normal
    // glVertexAttribPointer(1, 3, GL_FLOAT, GL_FALSE, 8 * sizeof(float), (void*)(3 * sizeof(float)));
    // glEnableVertexAttribArray(1);

    // // texcoord
    // glVertexAttribPointer(2, 2, GL_FLOAT, GL_FALSE, 8 * sizeof(float), (void*)(6 * sizeof(float)));
    // glEnableVertexAttribArray(2);

    // renderer->location_0 = glGetUniformLocation(renderer->material, "tex");
    // renderer->location_1 = glGetUniformLocation(renderer->material, "m_projection");
    // renderer->location_2 = glGetUniformLocation(renderer->material, "m_view");
    // wprintf(L"tex location: %d.\n", renderer->location_0);
    // wprintf(L"m_projection location: %d.\n", renderer->location_1);
    // wprintf(L"m_view location: %d.\n", renderer->location_2);
    











    // renderer = (renderers + renderers_count);
    // renderers_count++;
    // renderer->combined_vbo = NULL;
    // renderer->ubo_ssbo = 0;
    // renderer->instances_count = 1;
    // renderer->ubuffer_data = NULL;
    // renderer->ubuffer_data_size = 0;
    // renderer->material = font_mat;
    // renderer->type = gl_render_type_text;
    // glm_vec3_zero(renderer->position);
    // glm_vec3_zero(renderer->rotation);
    // renderer->position[0] = 8.0f + 16.0f;
    // renderer->position[1] = -8.0f - 16.0f;
    // renderer->indices_count = 6;
    // renderer->indices_type = GL_UNSIGNED_INT;

    // glGenVertexArrays(1, &(renderer->vao));
    // glBindVertexArray(renderer->vao);

    // glGenBuffers(1, &(renderer->vbo));
    // glBindBuffer(GL_ARRAY_BUFFER, renderer->vbo);
    // glBufferData(GL_ARRAY_BUFFER, sizeof(plane_vertices), plane_vertices, GL_STATIC_DRAW);

    // glGenBuffers(1, &(renderer->ebo));
    // glBindBuffer(GL_ELEMENT_ARRAY_BUFFER, renderer->ebo);
    // glBufferData(GL_ELEMENT_ARRAY_BUFFER, sizeof(plane_indices), plane_indices, GL_STATIC_DRAW);

    // // position
    // glVertexAttribPointer(0, 3, GL_FLOAT, GL_FALSE, 5 * sizeof(float), (void*)0);
    // glEnableVertexAttribArray(0);

    // // texcoord
    // glVertexAttribPointer(1, 2, GL_FLOAT, GL_FALSE, 5 * sizeof(float), (void*)(3 * sizeof(float)));
    // glEnableVertexAttribArray(1);

    // renderer->location_0 = glGetUniformLocation(renderer->material, "mvp");
    // renderer->location_1 = glGetUniformLocation(renderer->material, "atlas");
    // renderer->location_2 = glGetUniformLocation(renderer->material, "uv_xy_wh");
    // wprintf(L"MVP location: %d.\n", renderer->location_0);
    // wprintf(L"atlas: %d.\n", renderer->location_1);
    // wprintf(L"uv_xy_wh: %d.\n", renderer->location_2);

    return 0;
}