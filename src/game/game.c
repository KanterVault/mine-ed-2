#include "game.h"
#include "../engine/shader.h"
#include "../engine/texture.h"
#include "../engine/glyph.h"
#include "../engine/renderer.h"
#include "../engine/model_importer.h"
#include "../engine/global_data.h"
#include "../engine/engine_utils.h"

GLuint shader_dflt = 0; // Default
GLuint texture = 0;
GLuint tex_location = 0;
GLuint mvp_location = 0;



int init() {

    if (create_shader_program(&shader_dflt, "shaders/default.vert", "shaders/default.frag")) return 100;
    tex_location = glGetUniformLocation(shader_dflt, "tex");
    mvp_location = glGetUniformLocation(shader_dflt, "mvp");

    if (load_texture(&texture, "models/tex_0.png", true)) return 200;
    glActiveTexture(GL_TEXTURE0);
    glBindTexture(GL_TEXTURE_2D, texture);

    //if (load_model("models/anim.glb")) return 300;
    if (load_model("models/pony.glb")) return 400;

    return 0;
}



int input(float delta) {
    return 0;
}



int update(float delta) {

    third_person_camera();
    test_grid();
    
    // Отрисовка вообще всех загруженных мешей
    glEnable(GL_DEPTH_TEST);
    glDepthFunc(GL_LESS);
    glDepthMask(GL_TRUE);
    glEnable(GL_CULL_FACE);
    glCullFace(GL_BACK);
    glFrontFace(GL_CCW);
    glDisable(GL_BLEND);
    // glBlendFunc(GL_SRC_ALPHA, GL_ONE_MINUS_SRC_ALPHA);
    // glPolygonMode(GL_FRONT_AND_BACK, GL_LINE);
    glUseProgram(shader_dflt);

    glUniform1i(tex_location, 0);
    for (int i = 0; i < meshes_count; i++) {
        glBindVertexArray(meshes[i].vao);
        vec3 neg_position = GLM_VEC3_ZERO_INIT;
        mat4 transform;
        mat4 transform2;
        glm_mat4_identity(transform);
        glm_mat4_identity(transform2);
        glm_vec3_negate_to(camera_position_lerp, neg_position);
        glm_translate(transform, neg_position);
        glm_mat4_mulN((mat4 *[]){&proj, &view, &transform}, 3, mvp);
        // if (meshes[i].id == 8) {
        //     vec3 neg_position = GLM_VEC3_ZERO_INIT;
        //     mat4 transform;
        //     mat4 transform2;
        //     glm_mat4_identity(transform);
        //     glm_mat4_identity(transform2);
        //     glm_vec3_negate_to(camera_position_lerp, neg_position);
        //     glm_translate(transform, neg_position);
        //     glm_mat4_mulN((mat4 *[]){&proj, &view, &transform}, 3, mvp);
        // }
        // else {
        //     glm_mat4_mulN((mat4 *[]){&proj, &view, &meshes[i].world_matrix}, 3, mvp);
        // }
        glUniformMatrix4fv(mvp_location, 1, GL_FALSE, *mvp);
        glDrawElements(GL_TRIANGLES, meshes[i].indices_count, meshes[i].indices_type, 0);
    }
    return 0;
}



int dispose() {
    return 0;
}