#ifndef RENDERER
#define RENDERER

#include <glad/glad.h>
#include <cglm/cglm.h>
#include <cgltf.h>

typedef enum mesh_type {
    gl_render_type_mesh,
    gl_render_type_lines,
    gl_render_type_text
} mesh_type;

typedef struct mesh {
    int id;
    char* name;
    mesh_type type;
    GLuint vao;
    GLuint vbo;
    GLuint ebo;
    mat4 world_matrix;
    size_t indices_count;
    GLenum indices_type;
} mesh;

#endif