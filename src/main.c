#include <cgltf.h>
#define CGLTF_IMPLEMENTATION
#include <stb_image.h>
#define STB_IMAGE_IMPLEMENTATION
#include <stb_image.h>
#include <glad/glad.h>
#include <GLFW/glfw3.h>
#include <cglm/cglm.h>
#include <locale.h>
#include <fcntl.h>
#include "engine/texture.h"
#include "engine/global_data.h"
#include "engine/engine_utils.h"
#include "engine/init.h"
#include "engine/update.h"
#include "engine/input.h"
#include "engine/dispose.h"
#include "game/game.h"



void framebuffer_size_callback(GLFWwindow* window, int width, int height) {
    window_width = width;
    window_height = height;
    glViewport(0, 0, width, height);
}

double last_time = 0.0;
double current_time = 0.0;
float delta = 0.0;
float delta_lerp = 0.0;

int main(void) {

    // Локаль с поддержкой русского языка
    setlocale(LC_ALL, "");
    _setmode(_fileno(stdout), _O_U16TEXT);

    // Инициализация GLFW окна и графики OpenGL
    if (!glfwInit()) {
        wprintf(L"GLFW init error.\n");
        return -1;
    }
    glfwWindowHint(GLFW_CONTEXT_VERSION_MAJOR, 4);
    glfwWindowHint(GLFW_CONTEXT_VERSION_MINOR, 6);
    glfwWindowHint(GLFW_OPENGL_PROFILE, GLFW_OPENGL_CORE_PROFILE);
    window = glfwCreateWindow(640, 480, "Game", NULL, NULL);
    if (!window) {
        wprintf(L"Create window error.\n");
        glfwTerminate();
        return -2;
    }
    glfwMakeContextCurrent(window);
    if (!gladLoadGLLoader((GLADloadproc)glfwGetProcAddress)) {
        wprintf(L"GLAD init error.\n");
        glfwTerminate();
        return -3;
    }

    // Вывод информации о GPU и вывод версии OpenGL
    wchar_t* gpu_info_L16 = char_to_wchar(glGetString(GL_RENDERER));
    wchar_t* gpu_version_L16 = char_to_wchar(glGetString(GL_VERSION));
    wprintf(L"GPU: %s\n", gpu_info_L16);
    wprintf(L"OpenGL %s\n", gpu_version_L16);
    free(gpu_info_L16);
    free(gpu_version_L16);

    // Настройка GLFW окна и ввода
    glfwSwapInterval(1);
    stbi_set_flip_vertically_on_load(1);
    glfwSetFramebufferSizeCallback(window, framebuffer_size_callback);  
    if (glfwRawMouseMotionSupported()) glfwSetInputMode(window, GLFW_RAW_MOUSE_MOTION, GLFW_TRUE);
    glfwSetInputMode(window, GLFW_CURSOR, GLFW_CURSOR_NORMAL);
    glfwGetCursorPos(window, &cursorX, &cursorY);
    last_cursorX = cursorX;
    last_cursorY = cursorY;

    // Настройка OpenGL
    glEnable(GL_DEPTH_TEST);
    glDepthFunc(GL_LESS);
    glDepthMask(GL_TRUE);
    glEnable(GL_CULL_FACE);
    glCullFace(GL_BACK);
    glFrontFace(GL_CCW);
    glViewport(0, 0, 640, 480);
    glClearColor(0.1, 0.1, 0.2, 1.0);
    glClear(GL_COLOR_BUFFER_BIT | GL_DEPTH_BUFFER_BIT);
    //glPolygonMode(GL_FRONT_AND_BACK, GL_LINE); // Вместо полигонов - сетка
    
    if (internal_init() != 0) {
        wprintf(L"Internal_init error.\n");
        internal_dispose();
        return -4;
    }
    if (init() != 0) {
        wprintf(L"Init error.\n");
        internal_dispose();
        return -4;
    }

    while (!glfwWindowShouldClose(window)) {

        // Расчёт delta time, его интерполяция и клампирование для предотвращения NuN | undef
        current_time = glfwGetTime();
        delta = (float)(current_time - last_time);
        last_time = current_time;
        delta_lerp = glm_lerp(delta_lerp, delta, 26.0 * delta);
        delta = glm_clamp(delta, 0.003f, 0.06f);
        delta_lerp = glm_clamp(delta_lerp, 0.003f, 0.06f);

        // Системы управления ввода
        if (internal_input(delta_lerp) != 0) {
            wprintf(L"Internal input error.\n");
            internal_dispose();
            return 0;
        }
        if (input(delta_lerp) != 0) {
            wprintf(L"Input error.\n");
            internal_dispose();
            return 0;
        }

        // В случае, если используем скайбокс, можно отключить очистку
        glClear(GL_COLOR_BUFFER_BIT | GL_DEPTH_BUFFER_BIT);

        if (internal_update(delta_lerp) != 0) {
            wprintf(L"Internal update error.\n");
            internal_dispose();
            return -5;
        }
        if (update(delta_lerp) != 0) {
            wprintf(L"Update error.\n");
            internal_dispose();
            return -5;
        }

        // Обновить всё
        glfwSwapBuffers(window);
        glfwPollEvents();
    }
    dispose();
    internal_dispose();
    return 0;
}