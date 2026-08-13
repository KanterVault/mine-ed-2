#ifndef SHADER
#define SHADER

#include <glad/glad.h>

typedef struct read_shader_file_result {
    char* file_text;
    int error_code;
} read_shader_file_result;

typedef struct shader_result {
    GLuint shader;
    int error_code;
} shader_result;

shader_result create_shader(GLenum shader_type, char* source_code);
read_shader_file_result read_shader_file(char* file_name);
void cleanup_shaders_text(read_shader_file_result* result_0, read_shader_file_result* result_1);
void cleanup_shaders_compillers(GLuint* frag, GLuint* vert);
int create_shader_program(GLuint* prog, char* vert_file, char* frag_file);

#endif