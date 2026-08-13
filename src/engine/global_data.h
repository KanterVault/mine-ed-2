#ifndef GLOBAL_ENGINE_DATA
#define GLOBAL_ENGINE_DATA

#define MAX_ROOT_NODES (int)1000
#define MAX_MESHES_COUNT (int)1000
#define MAX_SHADERS_COUNT (int)20
#define MAX_TEXTURES_COUNT (int)20
#define MAX_FONT_TEXTURES_COUNT (int)2
#define MAX_GLYPH_COUNT (int)100
#define MAX_SKELETONS_COUNT (int)10

#include <glad/glad.h>
#include <GLFW/glfw3.h>
#include <cglm/cglm.h>
#include "glyph.h"
#include "renderer.h"
#include "node.h"
#include "animation.h"

// Окно
extern GLFWwindow* window;
extern int window_width;
extern int window_height;
extern GLuint grid_shader;
extern mesh* grid_mesh;
extern GLuint grid_mvp_location;


// Модели
extern node* root_nodes;
extern int root_nodes_count;
extern GLuint* shaders;
extern int shaders_count;
extern GLuint* textures;
extern int textures_count;
extern mesh* meshes;
extern int meshes_count;


// Текст
extern GLuint shader_font;
extern GLuint* font_textures;
extern int font_textures_count;
extern glyph* glyphs;
extern int glyphs_count;




// extern vec4* u_joint_matrix;
// extern versor* bone_quat_anim;
// extern vec3* bone_pos_anim;
// extern int testid;

extern double cursorX;
extern double cursorY;
extern double last_cursorX;
extern double last_cursorY;
extern bool mouse_lock;
extern vec3 move_vector;
extern vec3 camera_position;
extern vec2 camera_rotation;
extern vec3 camera_position_lerp;
extern vec2 camera_rotation_lerp;

extern int test_count;

extern GLint im_location;

extern float max_anim_time;

extern float fps;
extern mat4 view, proj, model, mvp;
extern vec3 neg_position;
extern float animation_timer;

#endif