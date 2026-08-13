#include <glad/glad.h>
#include <GLFW/glfw3.h>
#include <stdio.h>

#include "texture.h"
#include "data.h"
#include "stb_image.h"

int load_texture(unsigned int* tex, const char *path) {
    return 0;
    // int width, height, channels;
    // stbi_set_flip_vertically_on_load(1);
    // unsigned char *data = stbi_load(path, &width, &height, &channels, 0);
    // if (!data) return -1;

    // GLenum format = (channels == 4) ? GL_RGBA : GL_RGB;

    // glGenTextures(1, tex);
    // glBindTexture(GL_TEXTURE_2D, *tex);

    // glTexImage2D(GL_TEXTURE_2D, 0, format, width, height, 0, format, GL_UNSIGNED_BYTE, data);
    // glGenerateMipmap(GL_TEXTURE_2D);

    // // glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_WRAP_S, GL_REPEAT);	
    // // glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_WRAP_T, GL_REPEAT);
    // // glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_MIN_FILTER, GL_LINEAR_MIPMAP_LINEAR);
    // // glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_MAG_FILTER, GL_LINEAR);

    // glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_WRAP_S, GL_REPEAT);	
    // glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_WRAP_T, GL_REPEAT);
    // glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_MIN_FILTER, GL_NEAREST);
    // glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_MAG_FILTER, GL_NEAREST);

    // stbi_image_free(data);
    // return 0;
}

int load_textures()
{
    return 0;
    //return load_texture(&tex_0, "models/tex_0.png");
}

void dispose_textures()
{
    //glDeleteTextures(1, &tex_0);
}