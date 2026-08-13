#include <glad/glad.h>
#include <GLFW/glfw3.h>
#include <stdio.h>
#include <cglm/cglm.h>

#include "data.h"
#include "buffer.h"


int create_buffers()
{
    return 0;
    // glGenVertexArrays(1, &VAO);
    // glBindVertexArray(VAO);

    // glGenBuffers(1, &VBO);
    // glBindBuffer(GL_ARRAY_BUFFER, VBO);
    // glBufferData(GL_ARRAY_BUFFER, 192 * sizeof(float), vertices, GL_STATIC_DRAW);

    // glGenBuffers(1, &EBO);
    // glBindBuffer(GL_ELEMENT_ARRAY_BUFFER, EBO);
    // glBufferData(GL_ELEMENT_ARRAY_BUFFER, 36 * sizeof(int), indices, GL_STATIC_DRAW); 

    // glVertexAttribPointer(0, 3, GL_FLOAT, GL_FALSE, 8 * sizeof(float), (void*)0);
    // glVertexAttribPointer(1, 3, GL_FLOAT, GL_FALSE, 8 * sizeof(float), (void*)(3 * sizeof(float)));
    // glVertexAttribPointer(2, 2, GL_FLOAT, GL_FALSE, 8 * sizeof(float), (void*)(6 * sizeof(float)));
    // glEnableVertexAttribArray(0);
    // glEnableVertexAttribArray(1);
    // glEnableVertexAttribArray(2);

    // shader_prog = glCreateProgram();
    // glAttachShader(shader_prog, vert_shader);
    // glAttachShader(shader_prog, frag_shader);
    // glLinkProgram(shader_prog);
    // int  success;
    // char infoLog[512];
    // glGetProgramiv(shader_prog, GL_LINK_STATUS, &success);
    // if(!success) {
    //     glGetProgramInfoLog(shader_prog, 512, NULL, infoLog);
    //     printf("Shader compile errors: %s\n", infoLog);
    //     return -1;
    // }
    // glUseProgram(shader_prog);
    // glBindVertexArray(VAO);
    // matrix_id = glGetUniformLocation(shader_prog, "mat");
    // return 0;
}

void dispose_buffers()
{
    // glBindVertexArray(0);
    // glUseProgram(0);
    // glDetachShader(shader_prog, frag_shader);
    // glDetachShader(shader_prog, vert_shader);
    // glDeleteProgram(shader_prog);
    // glDeleteBuffers(1, &EBO);
    // glDeleteBuffers(1, &VBO);
    // glDisableVertexAttribArray(2);
    // glDisableVertexAttribArray(1);
    // glDisableVertexAttribArray(0);
    // glDeleteVertexArrays(1, &VAO);
}