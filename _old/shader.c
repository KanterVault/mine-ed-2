#include <glad/glad.h>
#include <GLFW/glfw3.h>
#include <stdio.h>
#include <stdlib.h>

#include "shader.h"
#include "data.h"

int create_shader(unsigned int* shader, char** shader_code, unsigned int shader_type)
{
    return 0;
    // *shader = glCreateShader(shader_type);
    // if (*shader == 0)
    // {
    //     printf("Create shader error.\n");
    //     return -1;
    // }
    // printf("Created shader at:%u\n", *shader);
    // const char* code_buffer_const[] = { *shader_code };
    // glShaderSource(*shader, 1, code_buffer_const, NULL);
    // glCompileShader(*shader);
    
    // int  success;
    // char infoLog[512];
    // glGetShaderiv(*shader, GL_COMPILE_STATUS, &success);

    // if(!success)
    // {
    //     glGetShaderInfoLog(*shader, 512, NULL, infoLog);
    //     printf("Shader compile errors: %s\n", infoLog);
    //     return -1;
    // }
    // return 0;
}

void dispose_shader(unsigned int* shader)
{
    // if (*shader == 0) return;
    // glDeleteShader(*shader);
    // printf("Shader deleted\n");
}

int create_shaders()
{
    // if (load_file(&vert_code_buffer, VERT_SHADER_F_NAME) != 0) return -1;
    // if (load_file(&frag_code_buffer, FRAG_SHADER_F_NAME) != 0) return -1;

    // if (create_shader(&vert_shader, &vert_code_buffer, GL_VERTEX_SHADER) != 0) return -1;
    // if (create_shader(&frag_shader, &frag_code_buffer, GL_FRAGMENT_SHADER) != 0) return -1;

    return 0;
}

void dispose_shaders()
{
    // dispose_shader(&frag_shader);
    // dispose_shader(&vert_shader);
    // dispose_file(&frag_code_buffer);
    // dispose_file(&vert_code_buffer);
}