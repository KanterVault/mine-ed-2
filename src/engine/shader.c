#include "shader.h"

#include <stdio.h>
#include <stdlib.h>
#include "engine_utils.h"
#include "global_data.h"

read_shader_file_result read_shader_file(char* file_name) {
    read_shader_file_result result = { NULL, -1 };
    FILE* file = fopen(file_name, "r");
    if (file == NULL){
        wprintf(L"File open error: %s.\n", file_name);
        result.error_code = -2;
        return result;
    }
    fseek(file, 0, SEEK_END);
    long file_size = ftell(file);
    fseek(file, 0, SEEK_SET);
    if (file_size == 0) {
        wprintf(L"File is empty: %s.\n", file_name);
        fclose(file);
        result.error_code = -3;
        return result;
    }
    result.file_text = malloc(sizeof(char) * file_size + 1);
    if (result.file_text == NULL) {
        wprintf(L"File malloc for file: %s.\n", file_name);
        fclose(file);
        result.error_code = -4;
        return result;
    }
    size_t bytes_read = fread((void*)result.file_text, sizeof(char), file_size, file);
    if (bytes_read == 0) {
        wprintf(L"Fread error for file: %s.\n", file_name);
        fclose(file);
        free(result.file_text);
        result.file_text = NULL;
        result.error_code = -5;
        return result;
    }
    *(result.file_text + bytes_read) = '\0';
    fclose(file);
    // wprintf(L"\nLoaded file: %s. Content:\n---------------------\n%s\n---------------------\n\n", file_name, result.file_text);
    result.error_code = 0;
    return result;
}

shader_result create_shader(GLenum shader_type, char* source_code) {
    shader_result result = { 0, -1 };
    result.shader = glCreateShader(shader_type);
    if (result.shader == 0) {
        wprintf(L"Create shader error.\n");
        result.error_code = -1;
        return result;
    }
    wprintf(L"Created shader at:%u\n", result.shader);
    const char* code_buffer_const[] = { source_code };
    glShaderSource(result.shader, 1, code_buffer_const, NULL);
    glCompileShader(result.shader);
    int success;
    char infoLog[512];
    glGetShaderiv(result.shader, GL_COMPILE_STATUS, &success);
    if(!success)
    {
        glGetShaderInfoLog(result.shader, 512, NULL, infoLog);
        glDeleteShader(result.shader);
        wchar_t* infoLogWC = char_to_wchar(infoLog);
        wprintf(L"Shader compile errors: %s\n", infoLogWC);
        free(infoLogWC);
        result.error_code = 2;
        return result;
    }
    result.error_code = 0;
    return result;
}

void cleanup_shaders_text(read_shader_file_result* result_0, read_shader_file_result* result_1) {
    if (result_0 != NULL) {
        if (result_0->file_text != NULL) wprintf(L"Deleted shader source for: %p.\n", result_0->file_text);
        free(result_0->file_text);
        result_0->file_text = NULL;
    }
    if (result_1 != NULL) {
        if (result_1->file_text != NULL) wprintf(L"Deleted shader source for: %p.\n", result_1->file_text);
        free(result_1->file_text);
        result_1->file_text = NULL;
    }
}

void cleanup_shaders_compillers(GLuint* frag, GLuint* vert) {
    if (frag != NULL && *frag != 0) {
        wprintf(L"Deleted shader compiller: %d.\n", *frag);
        glDeleteShader(*frag);
        *frag = 0;
    }
    if (vert != NULL && *vert != 0) {
        wprintf(L"Deleted shader compiller: %d.\n", *vert);
        glDeleteShader(*vert);
        *vert = 0;
    }
}

/**
 * @brief Загружает и компилирует GLSL шейдер
 * @brief 1) Загружает шейдер состоящий из двух файлов frag и vert
 * @brief 2) Компилирует, проверяет на наличие ошибок и возвращает ID
 * @param prog Ссылка на переменную, в которую будет установлен ID шейдера;
 * @param vert_file Путь к файлу vertex шейдера (например "shaders/default.vert")
 * @param frag_file Путь к файлу fragment шейдера (например "shaders/default.frag")
 * @return При отсутствии ошибок возвращает 0
 * @warning Не потокобезопасна
 * @warning Запускать либо в главном потоке либо с блокировкой цикла отрисовки
 * @warning Не требует очистки, это делает сам движок
 */
int create_shader_program(GLuint* prog, char* vert_file, char* frag_file) {
    read_shader_file_result vert_result_file = read_shader_file(vert_file);
    if (vert_result_file.error_code != 0) {
        wprintf(L"Read vert file error.\n");
        cleanup_shaders_text(&vert_result_file, NULL);
        return -1;
    }
    read_shader_file_result frag_result_file = read_shader_file(frag_file);
    if (frag_result_file.error_code != 0) {
        wprintf(L"Read frag file error.\n");
        cleanup_shaders_text(&vert_result_file, &frag_result_file);
        return -2;
    }
    shader_result vert_result_shader = create_shader(GL_VERTEX_SHADER, vert_result_file.file_text);
    if (vert_result_shader.error_code != 0) {
        wprintf(L"Create vert shader error.\n");
        cleanup_shaders_text(&vert_result_file, &frag_result_file);
        cleanup_shaders_compillers(&vert_result_shader.shader, NULL);
        return -3;
    }
    shader_result frag_result_shader = create_shader(GL_FRAGMENT_SHADER, frag_result_file.file_text);
    if (frag_result_shader.error_code != 0) {
        wprintf(L"Create frag shader error.\n");
        cleanup_shaders_text(&vert_result_file, &frag_result_file);
        cleanup_shaders_compillers(&vert_result_shader.shader, &frag_result_shader.shader);
        return -4;
    }
    *prog = glCreateProgram();
    if (*prog == 0) {
        wprintf(L"Create shader program error.\n");
        cleanup_shaders_text(&vert_result_file, &frag_result_file);
        cleanup_shaders_compillers(&vert_result_shader.shader, &frag_result_shader.shader);
        return -5;
    }
    wprintf(L"Created program: %d.\n", *prog);
    glAttachShader(*prog, vert_result_shader.shader);
    glAttachShader(*prog, frag_result_shader.shader);
    glLinkProgram(*prog);
    int success;
    char infoLog[512];
    glGetProgramiv(*prog, GL_LINK_STATUS, &success);
    if(!success) {
        glGetProgramInfoLog(*prog, 512, NULL, infoLog);
        wprintf(L"Shader compile errors: %s\n", infoLog);
        
        cleanup_shaders_text(&vert_result_file, &frag_result_file);
        cleanup_shaders_compillers(&vert_result_shader.shader, &frag_result_shader.shader);
        return -6;
    }
    wprintf(L"Linked shaders (vert: %d, frag: %d) to program: %d.\n", vert_result_shader.shader, frag_result_shader.shader, *prog);
    cleanup_shaders_text(&vert_result_file, &frag_result_file);
    cleanup_shaders_compillers(&vert_result_shader.shader, &frag_result_shader.shader);
    wprintf(L"Completed material program: %d.\n", *prog);
    
    shaders[shaders_count] = *prog;
    shaders_count++;

    return 0;
}