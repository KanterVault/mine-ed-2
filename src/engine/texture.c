#include "texture.h"
#include <stb_image.h>
#include "global_data.h"

/**
 * @brief Загружает текстуру
 * @param tex Ссылка на переменную, в которую будет установлен ID текстуры;
 * @param path Путь к файлу текстуры (например: "textures/terrain.png")
 * @param smooth Сглаживание true - linear / false - point
 * @return При отсутствии ошибок возвращает 0
 * @warning Не потокобезопасна
 * @warning Запускать либо в главном потоке либо с блокировкой цикла отрисовки
 * @warning Не требует очистки, это делает сам движок
 */
int load_texture(GLuint* tex, const char* path, bool smooth) {
    int width, height, channels;
    stbi_uc* data = stbi_load(path, &width, &height, &channels, 0);
    if (!data) {
        wprintf(L"Error imgae loading from: %s.\n", path);
        return -1;
    }
    GLenum format = GL_RGBA;
    switch (channels) {
    case 1: format = GL_RED; break;
    case 2: format = GL_RG; break;
    case 3: format = GL_RGB; break;
    case 4: format = GL_RGBA; break;
    default: format = GL_RGBA; break;
    }
    glGenTextures(1, tex);
    glBindTexture(GL_TEXTURE_2D, *tex);
    glTexImage2D(GL_TEXTURE_2D, 0, format, width, height, 0, format, GL_UNSIGNED_BYTE, data);

    glGenerateMipmap(GL_TEXTURE_2D);
    glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_WRAP_S, GL_REPEAT);	
    glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_WRAP_T, GL_REPEAT);
    if (smooth == true) {
        glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_MIN_FILTER, GL_LINEAR_MIPMAP_LINEAR);
        glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_MAG_FILTER, GL_LINEAR);
    }
    else {
        glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_MIN_FILTER, GL_NEAREST);
        glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_MAG_FILTER, GL_NEAREST);
    }
    stbi_image_free(data);
    wprintf(L"Created tex2d: %d.\n", *tex);

    textures[textures_count] = *tex;
    textures_count++;

    return 0;
}