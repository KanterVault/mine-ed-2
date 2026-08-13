#include "engine_utils.h"
#include <wchar.h>
#include <string.h>
#include "global_data.h"

// free after use!
char* wchar_to_char(const wchar_t* wide) {
    size_t len = wcstombs(NULL, wide, 0) + 1;
    char* narrow = malloc(len);
    if (narrow) wcstombs(narrow, wide, len);
    return narrow;
}

// free after use!
wchar_t* char_to_wchar(const char* narrow) {
    size_t len = mbstowcs(NULL, narrow, 0) + 1;
    wchar_t* wide = malloc(len * sizeof(wchar_t));
    if (wide) mbstowcs(wide, narrow, len);
    return wide;
}

void print(const char* text) {
    wchar_t* new_text = char_to_wchar(text);
    wprintf(L"%s\n", new_text);
    free(new_text);
}

long ms_to_nanosec(long ms) {
    return ms * (long)1000000;
}

void test_grid() {
    glEnable(GL_DEPTH_TEST);
    glDepthFunc(GL_LESS);
    glDepthMask(GL_TRUE);
    glDisable(GL_CULL_FACE);
    glDisable(GL_BLEND);
    glUseProgram(grid_shader);
    glBindVertexArray(grid_mesh->vao);
    glUniformMatrix4fv(grid_mvp_location, 1, GL_FALSE, *mvp);
    glDrawElements(GL_LINES, grid_mesh->indices_count, grid_mesh->indices_type, 0);
}

void free_camera() {
    glm_mat4_identity(view);
    glm_rotate(view, camera_rotation_lerp[0], GLM_XUP);
    glm_rotate(view, camera_rotation_lerp[1], GLM_YUP);
    glm_vec3_negate_to(camera_position_lerp, neg_position);
    glm_translate_to(view, neg_position, view);
    glm_perspective(glm_rad(75.0f), (float)window_width / (float)window_height, 0.01f, 3000.0f, proj);
    glm_mat4_identity(model);
    glm_mat4_mulN((mat4 *[]){&proj, &view, &model}, 3, mvp);
}

void third_person_camera() {
    glm_mat4_identity(view);
    glm_translate_to(view, (vec3){0.0f, 0.0f, -4.0f}, view);
    glm_rotate(view, camera_rotation_lerp[0], GLM_XUP);
    glm_rotate(view, camera_rotation_lerp[1], GLM_YUP);
    //glm_vec3_negate_to(camera_position_lerp, neg_position);
    glm_translate_to(view, (vec3){0.0f, -1.2f, 0.0f}, view);
    glm_perspective(glm_rad(75.0f), (float)window_width / (float)window_height, 0.01f, 3000.0f, proj);
    glm_mat4_identity(model);
    glm_mat4_mulN((mat4 *[]){&proj, &view, &model}, 3, mvp);
}

// Записывает codepoint в UTF-8, возвращает кол-во записанных байт
int codepoint_to_utf8(uint32_t cp, char *out) {
    if (cp <= 0x7F) {
        out[0] = cp;
        return 1;
    } else if (cp <= 0x7FF) {
        out[0] = 0xC0 | (cp >> 6);
        out[1] = 0x80 | (cp & 0x3F);
        return 2;
    } else if (cp <= 0xFFFF) {
        out[0] = 0xE0 | (cp >> 12);
        out[1] = 0x80 | ((cp >> 6) & 0x3F);
        out[2] = 0x80 | (cp & 0x3F);
        return 3;
    } else if (cp <= 0x10FFFF) {
        out[0] = 0xF0 | (cp >> 18);
        out[1] = 0x80 | ((cp >> 12) & 0x3F);
        out[2] = 0x80 | ((cp >> 6) & 0x3F);
        out[3] = 0x80 | (cp & 0x3F);
        return 4;
    }
    return 0;
}

// Декодирует строку вида \uXXXX в UTF-8
char *decode_unicode_escapes(const char *input) {
    size_t len = strlen(input);
    char *out = malloc(len * 4 + 1);  // в худшем случае 4 байта на символ
    size_t i = 0, j = 0;

    while (i < len) {
        if (input[i] == '\\' && input[i+1] == 'u') {
            // Читаем 4 hex-цифры
            char hex[5] = {0};
            strncpy(hex, input + i + 2, 4);
            uint32_t cp = (uint32_t)strtol(hex, NULL, 16);
            j += codepoint_to_utf8(cp, out + j);
            i += 6;  // \uXXXX = 6 символов
        } else {
            out[j++] = input[i++];
        }
    }
    out[j] = '\0';
    return out;
}

#ifdef _WIN32
#include <windows.h>

void print_utf8(const char* str) {
    wchar_t wbuf[512];
    int len = MultiByteToWideChar(CP_UTF8, 0, str, -1, wbuf, 512);
    HANDLE hout = GetStdHandle(STD_OUTPUT_HANDLE);
    WriteConsoleW(hout, wbuf, len - 1, NULL, NULL);
    WriteConsoleW(hout, L"\n", 1, NULL, NULL);
}

#else
// Linux / macOS — терминал UTF-8 по умолчанию
void print_utf8(const char* str) {
    printf("%s\n", str);
}
#endif

// \uXXXX -> UTF-8
static int codepoint_to_utf8_parse(unsigned int cp, char* out) {
    if (cp < 0x80) {
        out[0] = cp; return 1;
    } else if (cp < 0x800) {
        out[0] = 0xC0 | (cp >> 6);
        out[1] = 0x80 | (cp & 0x3F); return 2;
    } else {
        out[0] = 0xE0 | (cp >> 12);
        out[1] = 0x80 | ((cp >> 6) & 0x3F);
        out[2] = 0x80 | (cp & 0x3F); return 3;
    }
}

char* decode_unicode_escapes_parse(const char* src) {
    size_t len = strlen(src);
    char* out = malloc(len * 3 + 1);
    int i = 0, j = 0;
    while (src[i]) {
        if (src[i] == '\\' && src[i+1] == 'u') {
            unsigned int cp;
            sscanf(&src[i+2], "%4x", &cp);
            j += codepoint_to_utf8_parse(cp, &out[j]);
            i += 6;
        } else {
            out[j++] = src[i++];
        }
    }
    out[j] = '\0';
    return out;
}