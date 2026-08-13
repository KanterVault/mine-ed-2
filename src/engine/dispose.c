#include "dispose.h"
#include "global_data.h"
#include "../game/game.h"
#include "animation.h"

void dispose_node(node* node) {
    if (node->children_nodes != NULL) {
        for (int i = 0; i < node->children_nodes_count; i++) {
            dispose_node(node->children_nodes + i);
        }
        free(node->children_nodes);
        node->children_nodes = NULL;
        node->children_nodes_count = 0;
    }
}

void internal_dispose() {

    // thread_live = false;
    // if (math_threads != NULL) {
    //     for (int i = 0; i < threads_count; i++) {
    //         pthread_join(*(math_threads + i), NULL);
    //     }
    //     math_threads = NULL;
    //     wprintf(L"Math_thread stopped.\n");
    // }
    // if (args != NULL) {
    //     free(args);
    //     args = NULL;
    // }
    glfwSetInputMode(window, GLFW_CURSOR, GLFW_CURSOR_NORMAL);
    glUseProgram(0);
    glBindVertexArray(0);
    if (shaders != NULL) {
        for (int i = 0; i < shaders_count; i++) {
            if (shaders[i] != 0) {
                wprintf(L"Material: %d deleted.\n", shaders[i]);
                glDeleteProgram(shaders[i]);
                shaders[i] = 0;
            }
        }
        shaders_count = 0;
        free(shaders);
        shaders = NULL;
        wprintf(L"Shaders deleted.\n");
    }
    if (textures != NULL) {
        for (int i = 0; i < textures_count; i++) {
            if (textures[i] != 0) {
                wprintf(L"Texture: %d deleted.\n", textures[i]);
                glDeleteTextures(1, &textures[i]);
                textures[i] = 0;
            }
        }
        textures_count = 0;
        free(textures);
        textures = NULL;
        wprintf(L"Textures deleted.\n");
    }
    if (font_textures != NULL) {
        for (int i = 0; i < font_textures_count; i++) {
            if (font_textures[i] != 0) {
                wprintf(L"Font texture: %d deleted.\n", font_textures[i]);
                glDeleteTextures(1, &font_textures[i]);
                font_textures[i] = 0;
            }
        }
        font_textures_count = 0;
        free(font_textures);
        font_textures = NULL;
        wprintf(L"Fonts deleted.\n");
    }
    if (glyphs != NULL) {
        glyphs_count = 0;
        free(glyphs);
        glyphs = NULL;
    }
    if (meshes != NULL) {
        for (int i = 0; i < meshes_count; i++) {
            mesh* renderer = meshes + i;
            glDeleteBuffers(1, &renderer->ebo);
            glDeleteBuffers(1, &renderer->vbo);
            glDeleteVertexArrays(1, &renderer->vao);
            free(renderer->name);
        }
        meshes_count = 0;
        free(meshes);
        meshes = NULL;
        wprintf(L"Meshes deleted.\n");
    }
    if (grid_mesh != NULL) {
        glDeleteBuffers(1, &grid_mesh->ebo);
        glDeleteBuffers(1, &grid_mesh->vbo);
        glDeleteVertexArrays(1, &grid_mesh->vao);
        free(grid_mesh);
        grid_mesh = NULL;
        wprintf(L"Grid mesh disposed.\n");
    }
    if (root_nodes != NULL) {
        for (int i = 0; i < root_nodes_count; i++) {
            dispose_node(root_nodes + i);
        }
        free(root_nodes);
        root_nodes = NULL;
        root_nodes_count = 0;
        wprintf(L"Nodes disposed.\n");
    }
    

    // if (u_joint_matrix != NULL) {
    //     free(u_joint_matrix);
    //     u_joint_matrix = NULL;
    // }
    // if (bone_quat_anim != NULL) {
    //     free(bone_quat_anim);
    //     bone_quat_anim = NULL;
    // }
    // if (bone_pos_anim != NULL) {
    //     free(bone_pos_anim);
    //     bone_pos_anim = NULL;
    // }

    if (window != NULL) {
        glfwTerminate();
        window = NULL;
        wprintf(L"Deleted GLFW window.\n");
    }
    wprintf(L"All resources disposed.\n");
}