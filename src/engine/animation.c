#include "animation.h"
#include "global_data.h"

// // //glm_rotate(local_matrix, glm_rad((float)testid * 360.0f / 16.0f), GLM_XUP);
// // for (int j = 0; j < data->skins->joints_count; j++) {
// //     cgltf_node* nd = *(data->skins->joints + j);
// //     if (node == nd && j == 10) {
// //         glm_rotate(local_matrix, glm_rad((float)testid * 360.0f / 16.0f), GLM_XUP);
// //     }
// // }
// //mat4 ubuffer[test_instance_count * test_instance_count];
// //bool test = false;

// void update_skin_matrix(cgltf_node* node, mat4 parent_world) {
//     if (!node) return;
//     mat4 T = GLM_MAT4_IDENTITY_INIT;
//     mat4 R = GLM_MAT4_IDENTITY_INIT;
//     mat4 S = GLM_MAT4_IDENTITY_INIT;
//     mat4 local;
//     mat4 world;
//     mat4 ibm;
//     if (node->has_scale) glm_scale(S, node->scale);
//     versor q = {node->rotation[0], node->rotation[1],
//                 node->rotation[2], node->rotation[3]};
//     // if (node->has_rotation) glm_quat_mat4(q, R);
//     // if (node->has_translation) glm_translate(T, node->translation);
//     for (int j = 0; j < data->skins->joints_count; j++) {
//         cgltf_node* nd = *(data->skins->joints + j);
//         if (node == nd) {
//             vec3 anim_pos;
//             anim_pos[0] = bone_pos_anim[j][0];
//             anim_pos[1] = bone_pos_anim[j][1];
//             anim_pos[2] = bone_pos_anim[j][2];
//             versor anim_quat;
//             anim_quat[0] = bone_quat_anim[j][0];
//             anim_quat[1] = bone_quat_anim[j][1];
//             anim_quat[2] = bone_quat_anim[j][2];
//             anim_quat[3] = bone_quat_anim[j][3];
//             glm_quat_mat4(anim_quat, R);
//             glm_translate(T, anim_pos);
//             if (node == nd && j == 11) {
//                 glm_rotate(R, glm_rad((float)testid * 360.0f / -16.0f), GLM_ZUP);
//             }
//             break;
//         }
//     }
//     glm_mat4_mul(T, R, local);
//     glm_mat4_mul(local, S, local);
//     glm_mat4_mul(parent_world, local, world);
//     cgltf_skin* skin = data->skins;
//     for (int i = 0; i < skin->joints_count; i++) {
//         if (skin->joints[i] == node) {
//             cgltf_accessor_read_float(skin->inverse_bind_matrices, i, (float*)ibm, 16);
//             glm_mat4_mul(world, ibm, *(((mat4*)u_joint_matrix) + i));
//             break;
//         }
//     }
//     for (int c = 0; c < node->children_count; c++)
//         update_skin_matrix(node->children[c], world);
// }

// float get_animation_duration(cgltf_animation* anim) {
//     float duration = 0.0f;
//     for (int c = 0; c < anim->channels_count; c++) {
//         cgltf_animation_sampler* sampler = anim->channels[c].sampler;
//         int last = sampler->input->count - 1;
//         float time;
//         cgltf_accessor_read_float(sampler->input, last, &time, 1);
//         if (time > duration) duration = time;
//     }
//     return duration;
// }