#include "input.h"
#include "global_data.h"

bool trigger_once_id1 = false;
bool trigger_once_id2 = false;
bool trigger_once_m0 = false;
bool trigger_once_m1 = false;
float press_timer = 0.0f;
int internal_input(float delta) {
    if (glfwGetMouseButton(window, GLFW_MOUSE_BUTTON_LEFT) == GLFW_PRESS) {
        if (trigger_once_m0 == false && mouse_lock == false) {
            trigger_once_m0 = true;
            mouse_lock = true;
            wprintf(L"Mouse is captured.\n");
            glfwSetInputMode(window, GLFW_CURSOR, GLFW_CURSOR_DISABLED);
            glfwGetCursorPos(window, &cursorX, &cursorY);
            last_cursorX = cursorX;
            last_cursorY = cursorY;
        }
    }
    else trigger_once_m0 = false;
    if (glfwGetKey(window, GLFW_KEY_ESCAPE) == GLFW_PRESS) {
        if (trigger_once_m1 == false && mouse_lock == true) {
            trigger_once_m1 = true;
            mouse_lock = false;
            wprintf(L"Mouse is free.\n");
            glfwSetInputMode(window, GLFW_CURSOR, GLFW_CURSOR_NORMAL);
            glfwGetCursorPos(window, &cursorX, &cursorY);
            last_cursorX = cursorX;
            last_cursorY = cursorY;
            // wprintf(L"Escape button pressed. Dispose...\n\n");
            // return -1;
        }
    }
    else trigger_once_m1 = false;
    glm_vec3_zero(move_vector);
    if (mouse_lock == true) {
        if (glfwGetKey(window, GLFW_KEY_W) == GLFW_PRESS) move_vector[2] -= 1.0f;
        if (glfwGetKey(window, GLFW_KEY_S) == GLFW_PRESS) move_vector[2] += 1.0f;
        if (glfwGetKey(window, GLFW_KEY_D) == GLFW_PRESS) move_vector[0] += 1.0f;
        if (glfwGetKey(window, GLFW_KEY_A) == GLFW_PRESS) move_vector[0] -= 1.0f;
        if (glfwGetKey(window, GLFW_KEY_E) == GLFW_PRESS) move_vector[1] += 1.0f;
        if (glfwGetKey(window, GLFW_KEY_Q) == GLFW_PRESS) move_vector[1] -= 1.0f;
        if (glfwGetKey(window, GLFW_KEY_1) == GLFW_PRESS) {
            press_timer += delta;
            if (press_timer > 0.1) {
                //testid = (int)glm_clamp(testid - 1, 0, 16);
                press_timer = 0.0f;
            }
            //if (trigger_once_id1 == true) {
            //    trigger_once_id1 = false;
            //}
        } else {
            trigger_once_id1 = true;
        }
        if (glfwGetKey(window, GLFW_KEY_2) == GLFW_PRESS) {
            press_timer += delta;
            if (press_timer > 0.1) {
                //testid = (int)glm_clamp(testid + 1, 0, 16);
                press_timer = 0.0f;
            }
            //if (trigger_once_id2 == true) {
            //    trigger_once_id2 = false;
            //}
        }
        else {
            trigger_once_id2 = true;
        }
    }
    glm_normalize(move_vector);
    glm_vec3_rotate(move_vector, -camera_rotation[1], GLM_YUP);
    if (glfwGetKey(window, GLFW_KEY_LEFT_SHIFT) == GLFW_PRESS) glm_vec3_scale(move_vector, delta * 15.0f, move_vector);
    else glm_vec3_scale(move_vector, delta * 2.8f, move_vector);
    glm_vec3_add(camera_position, move_vector, camera_position);
    glfwGetCursorPos(window, &cursorX, &cursorY);
    if (mouse_lock == true) {
        camera_rotation[1] += (float)(cursorX - last_cursorX) * 0.003f;
        camera_rotation[0] += (float)(cursorY - last_cursorY) * 0.003f;
        camera_rotation[0] = glm_clamp(camera_rotation[0], -GLM_PI_2f, GLM_PI_2f);
    }
    last_cursorX = cursorX;
    last_cursorY = cursorY;
    glm_vec2_lerp(camera_rotation_lerp, camera_rotation, 22.0 * delta, camera_rotation_lerp);
    glm_vec3_lerp(camera_position_lerp, camera_position, 22.0 * delta, camera_position_lerp);
    return 0;
}