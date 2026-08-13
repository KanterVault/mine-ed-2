#include "update.h"

#include <string.h>
#include "global_data.h"
#include "animation.h"

int internal_update(float delta) {




    // wprintf(L"Position: (%f, %f, %f).\n", camera_position_lerp[0], camera_position_lerp[1], camera_position_lerp[2]);
    // wprintf(L"Rotation: (%f, %f).\n", camera_rotation_lerp[0], camera_rotation_lerp[1]);



    // animation_timer += delta;
    // if (animation_timer > max_anim_time) animation_timer = 0.0f;

    // cgltf_node* nd = data->skins->joints[0];
    // mat4 R = GLM_MAT4_IDENTITY_INIT;
    // versor anim_quat;
    // anim_quat[0] = bone_quat_anim[0][0];
    // anim_quat[1] = bone_quat_anim[0][1];
    // anim_quat[2] = bone_quat_anim[0][2];
    // anim_quat[3] = bone_quat_anim[0][3];
    // glm_quat_mat4(anim_quat, R);
    // update_skin_matrix(nd, R);

    // cgltf_animation* anim = data->animations + 1;
    // int key_frames_count = anim->samplers->input->count;

    // for (int c = 0; c < anim->channels_count; c++) {
    //     cgltf_animation_channel* channel = anim->channels + c;
    //     cgltf_animation_sampler* sampler = channel->sampler;
    //     int joint_idx = -1;
    //     for (int j = 0; j < data->skins->joints_count; j++) {
    //         if (data->skins->joints[j] == channel->target_node) {
    //             joint_idx = j;
    //             break;
    //         }
    //     }
    //     if (joint_idx == -1) continue;
    //     int count = sampler->input->count;
    //     for (int t = 0; t < count; t++) {
    //         float time;
    //         cgltf_accessor_read_float(sampler->input, t, &time, 1);
    //         if (time >= animation_timer) {
    //             if (channel->target_path == cgltf_animation_path_type_rotation) {
    //                 float* qptr = (float*)(bone_quat_anim + joint_idx);
    //                 cgltf_accessor_read_float(sampler->output, t, qptr, 4);
    //             } else if (channel->target_path == cgltf_animation_path_type_translation) {
    //                 float* pptr = (float*)(bone_pos_anim + joint_idx);
    //                 cgltf_accessor_read_float(sampler->output, t, pptr, 3);
    //             }
    //             break;
    //         }
    //     }
    // }




    // for (int r = 0; r < renderers_count; r++) {
    //     gl_renderer* renderer = (renderers + r);
    //     glUseProgram(renderer->material);

    //     glm_mat4_identity(view);
    //     glm_rotate(view, camera_rotation_lerp[0], GLM_XUP);
    //     glm_rotate(view, camera_rotation_lerp[1], GLM_YUP);
    //     glm_vec3_negate_to(camera_position_lerp, neg_position);
    //     glm_translate_to(view, neg_position, view);
    //     glm_perspective(glm_rad(75.0f), (float)window_width / (float)window_height, 0.01f, 3000.0f, proj);

    //     // wprintf(L"Position: (%f, %f, %f).\n", camera_position_lerp[0], camera_position_lerp[1], camera_position_lerp[2]);
    //     // wprintf(L"Rotation: (%f, %f).\n", camera_rotation_lerp[0], camera_rotation_lerp[1]);

        
    //     if (renderer->type == gl_render_type_static_mesh) {
    //         glEnable(GL_DEPTH_TEST);
    //         glDepthFunc(GL_LESS);
    //         glDepthMask(GL_TRUE);
    //         glEnable(GL_CULL_FACE);
    //         glCullFace(GL_BACK);
    //         glFrontFace(GL_CCW);
    //         glDisable(GL_BLEND);
    //         // glBlendFunc(GL_SRC_ALPHA, GL_ONE_MINUS_SRC_ALPHA);
    //         // glPolygonMode(GL_FRONT_AND_BACK, GL_LINE);
    //         //a += delta * 34.0;
    //         //b += delta * 61.0;

    //         glBindVertexArray(renderer->vao);
            
    //         glActiveTexture(GL_TEXTURE0);
    //         glBindTexture(GL_TEXTURE_2D, ter_1);
    //         glUniform1i(renderer->location_0, 0);

    //         glUniformMatrix4fv(renderer->location_1, 1, GL_FALSE, *proj);
    //         glUniformMatrix4fv(renderer->location_2, 1, GL_FALSE, *view);
    //         glUniform1i(renderer->location_3, testid);

    //         // glBindBuffer(GL_UNIFORM_BUFFER, renderer->ubo_ssbo);
    //         // glBufferSubData(GL_UNIFORM_BUFFER, 0, sizeof(ubuffer), ubuffer);
    //         // glDrawElementsInstanced(GL_TRIANGLES, renderer->indices_count, renderer->indices_type, 0, 200 * 200);

    //         glBindBuffer(GL_SHADER_STORAGE_BUFFER, renderer->ubo_ssbo);
    //         glBufferSubData(GL_SHADER_STORAGE_BUFFER, 0, sizeof(mat4) * 17 * 1, u_joint_matrix);
    //         glDrawElementsInstanced(GL_TRIANGLES, renderer->indices_count, renderer->indices_type, 0, renderer->instances_count);
            
    //         // glDrawElements(GL_LINES, renderer->indices_count, renderer->indices_type, 0);
    //         // glUniformMatrix4fv(renderer->location_0, 1, GL_FALSE, *mvp);
    //         // glUniformMatrix3fv(renderer->location_1, 1, GL_FALSE, *im);
    //         // glDrawElements(GL_TRIANGLES, renderer->indices_count, renderer->indices_type, 0);
    //     }
    //     else if (renderer->type == gl_render_type_lines) {
    //         glEnable(GL_DEPTH_TEST);
    //         glDepthFunc(GL_LESS);
    //         glDepthMask(GL_TRUE);
    //         glDisable(GL_CULL_FACE);
    //         // glCullFace(GL_BACK);
    //         // glFrontFace(GL_CW);
    //         glDisable(GL_BLEND);
    //         // glBlendFunc(GL_SRC_ALPHA, GL_ONE_MINUS_SRC_ALPHA);
    //         // glPolygonMode(GL_FRONT_AND_BACK, GL_LINE);
    //         glBindVertexArray(renderer->vao);
    //         glm_mat4_identity(model);
    //         glm_perspective(glm_rad(75.0f), (float)window_width / (float)window_height, 0.01f, 3000.0f, proj);
    //         glm_mat4_mulN((mat4 *[]){&proj, &view, &model}, 3, mvp);
    //         glUniformMatrix4fv(renderer->location_0, 1, GL_FALSE, *mvp);
    //         //glUniform3fv(renderer->location_1, 1, (vec3){1.0f, 0.0f, 0.0f});
    //         glDrawElements(GL_LINES, renderer->indices_count, renderer->indices_type, 0);
    //     }
    //     else if (renderer->type == gl_render_type_text) {
    //         glDisable(GL_DEPTH_TEST);
    //         // glDepthFunc(GL_LESS);
    //         // glDepthMask(GL_TRUE);
    //         glDisable(GL_CULL_FACE);
    //         // glCullFace(GL_BACK);
    //         // glFrontFace(GL_CW);
    //         // glPolygonMode(GL_FRONT_AND_BACK, GL_LINE);
    //         glEnable(GL_BLEND);
    //         glBlendFunc(GL_SRC_ALPHA, GL_ONE_MINUS_SRC_ALPHA);

    //         fps = glm_lerp(fps, 1.0f / delta, 16.0 * delta);
    //         size_t buf_size = 150;
    //         char buffer[150] = "FPS: ";
    //         int p_offset = 7;
    //         p_offset += snprintf((buffer + p_offset), buf_size, "%.0f", fps);
    //         memcpy(buffer + p_offset, "\nPosition: (", 12);
    //         p_offset += 12;
    //         p_offset += snprintf((buffer + p_offset), buf_size, "%.2f", camera_position[0]);
    //         buffer[p_offset + 1] = ',';
    //         buffer[p_offset + 2] = ' ';
    //         p_offset += 3;
    //         p_offset += snprintf((buffer + p_offset), buf_size, "%.2f", camera_position[1]);
    //         buffer[p_offset + 1] = ',';
    //         buffer[p_offset + 2] = ' ';
    //         p_offset += 3;
    //         p_offset += snprintf((buffer + p_offset), buf_size, "%.2f", camera_position[2]);
    //         buffer[p_offset + 1] = ')';
    //         buffer[p_offset + 2] = '\n';
    //         p_offset += 3;
    //         memcpy(buffer + p_offset, "Rotation: (", 11);
    //         p_offset += 11;
    //         p_offset += snprintf((buffer + p_offset), buf_size, "%.0f", glm_deg(camera_rotation[0]));
    //         buffer[p_offset + 1] = ',';
    //         buffer[p_offset + 2] = ' ';
    //         p_offset += 3;
    //         p_offset += snprintf((buffer + p_offset), buf_size, "%.0f", glm_deg(camera_rotation[1]));
    //         buffer[p_offset + 1] = ')';
    //         p_offset += 2;
    //         memcpy(buffer + p_offset, "\nAnimation id: ", 16);
    //         p_offset += 16;
    //         p_offset += snprintf((buffer + p_offset), buf_size, "%d", testid);
    //         p_offset += 2;
    //         memcpy(buffer + p_offset, "/16\nAnimation time: ", 21);
    //         p_offset += 21;
    //         p_offset += snprintf((buffer + p_offset), buf_size, "%.3f", animation_timer);
    //         p_offset += 2;

            

    //         glBindVertexArray(renderer->vao);
    //         int caret = 0;
    //         int newline = 0;
    //         for (int i = 0; i < p_offset; i++) {
    //             if (buffer[i] == '\n') {
    //                 caret = 0;
    //                 newline++;
    //                 continue;
    //             }
    //             for (int g = 0; g < glyphs_count; g++) {
    //                 glyph* c_glyph = glyphs + g;
    //                 if(c_glyph->id == buffer[i]) {
    //                     //print_glyph(c_glyph);
    //                     vec4 glyph_offsets = {
    //                         (float)(c_glyph->x),
    //                         (float)(c_glyph->y),
    //                         (float)(c_glyph->width),
    //                         (float)(c_glyph->height),
    //                     };
    //                     glm_vec4_scale(glyph_offsets, 1.0 / 256.0, glyph_offsets);
    //                     glm_mat4_identity(model);
    //                     glm_mat4_identity(view);
    //                     //float sc = 1.0f / 16.0f * 10.0f;
    //                     //glm_scale(view, (vec3){ sc, sc, sc });
    //                     glm_mat4_identity(proj);
    //                     glm_mat4_identity(mvp);
    //                     glm_translate(model, (vec3){
    //                         renderer->position[0] + (float)caret + (float)c_glyph->xoffset,
    //                         renderer->position[1] - (float)c_glyph->yoffset - 25.0f * (float)newline,
    //                         0.0f
    //                     });
    //                     caret += c_glyph->xadvance;
    //                     glm_scale(model, (vec3){ c_glyph->width, c_glyph->height, 0.0f });
    //                     glm_ortho(0.0, (float)window_width, -(float)window_height, 0.0f, -50.0f, 50.0f, proj);
    //                     glm_mat4_mulN((mat4 *[]){&proj, &view, &model}, 3, mvp);
    //                     glUniform4fv(renderer->location_2, 1, glyph_offsets);
    //                     glUniformMatrix4fv(renderer->location_0, 1, GL_FALSE, *mvp);
    //                     glActiveTexture(GL_TEXTURE0);
    //                     glBindTexture(GL_TEXTURE_2D, font_tex);
    //                     glUniform1i(renderer->location_1, 0);
    //                     glDrawElements(GL_TRIANGLES, renderer->indices_count, renderer->indices_type, 0);
    //                 }
    //             }
    //         }
    //     }
    // }
    return 0;
}