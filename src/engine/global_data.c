#include "global_data.h"

// Окно
GLFWwindow* window = NULL;
int window_width = 640;
int window_height = 480;
GLuint grid_shader = 0;
mesh* grid_mesh = NULL;
GLuint grid_mvp_location = 0;

// Модели
node* root_nodes = NULL;
int root_nodes_count = 0;
GLuint* shaders = NULL;
int shaders_count = 0;
GLuint* textures = NULL;
int textures_count = 0;
mesh* meshes = NULL;
int meshes_count = 0;

// Текст
GLuint shader_font = 0;
GLuint* font_textures = NULL;
int font_textures_count = 0;
glyph* glyphs = NULL;
int glyphs_count = 0;



// vec4* u_joint_matrix = NULL;
// versor* bone_quat_anim = NULL;
// vec3* bone_pos_anim = NULL;
// int testid = 0;

double cursorX = 0.0;
double cursorY = 0.0;
double last_cursorX = 0.0;
double last_cursorY = 0.0;
bool mouse_lock = false;
vec3 move_vector = { 0.0f, 0.0f, 0.0f };
vec3 camera_position = { -2.270117f, 3.098969f, 4.187511f };
vec2 camera_rotation = { 0.562507f, 0.497731f };
vec3 camera_position_lerp = { -2.270117f, 3.098969f, 4.187511f };
vec2 camera_rotation_lerp = { 0.562507f, 0.497731f };

int test_count = 57;

GLint im_location;

float max_anim_time = 0.0f;

float fps = 0.0f;
mat4 view, proj, model, mvp;
vec3 neg_position;
float animation_timer = 0.0f;
