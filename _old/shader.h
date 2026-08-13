#ifndef SHADER
#define SHADER

#define VERT_SHADER_F_NAME "shaders/vert.glsl"
#define FRAG_SHADER_F_NAME "shaders/frag.glsl"

int create_shader(unsigned int* shader, char** shader_code, unsigned int shader_type);
void dispose_shader(unsigned int* shader);

int create_shaders();
void dispose_shaders();

#endif