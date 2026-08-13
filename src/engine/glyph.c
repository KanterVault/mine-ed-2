#include "glyph.h"
#include <wchar.h>
#include <fcntl.h>
#include "global_data.h"

glyph parse_glyph(const char* str) {
    glyph g = {0};
    
    // Копируем строку, так как будем её модифицировать
    char* buffer = strdup(str);
    if (!buffer) return g;
    
    // Разбиваем строку на токены по пробелам
    char* token = strtok(buffer, " ");
    
    while (token != NULL) {
        // Ищем знак равенства
        char* eq = strchr(token, '=');
        if (eq) {
            *eq = '\0';  // Разделяем ключ и значение
            char* key = token;
            char* value = eq + 1;
            
            // Преобразуем значение в число
            int int_value = atoi(value);
            
            // Сравниваем ключи и заполняем структуру
            if (strcmp(key, "id") == 0) {
                g.id = (char)int_value;
            }
            else if (strcmp(key, "x") == 0) {
                g.x = int_value;
            }
            else if (strcmp(key, "y") == 0) {
                g.y = int_value;
            }
            else if (strcmp(key, "width") == 0) {
                g.width = int_value;
            }
            else if (strcmp(key, "height") == 0) {
                g.height = int_value;
            }
            else if (strcmp(key, "xoffset") == 0) {
                g.xoffset = int_value;
            }
            else if (strcmp(key, "yoffset") == 0) {
                g.yoffset = int_value;
            }
            else if (strcmp(key, "xadvance") == 0) {
                g.xadvance = int_value;
            }
            else if (strcmp(key, "page") == 0) {
                g.page = int_value;
            }
            else if (strcmp(key, "chnl") == 0) {
                g.chnl = int_value;
            }
        }
        
        token = strtok(NULL, " ");
    }
    
    free(buffer);
    return g;
}

// Функция для вывода структуры (для отладки)
void print_glyph(const glyph* g) {
    wprintf(L"id: %d (char: '%c')\n", g->id, g->id);
    wprintf(L"x: %d\n", g->x);
    wprintf(L"y: %d\n", g->y);
    wprintf(L"width: %d\n", g->width);
    wprintf(L"height: %d\n", g->height);
    wprintf(L"xoffset: %d\n", g->xoffset);
    wprintf(L"yoffset: %d\n", g->yoffset);
    wprintf(L"xadvance: %d\n", g->xadvance);
    wprintf(L"page: %d\n", g->page);
    wprintf(L"chnl: %d\n", g->chnl);
}

int load_font(char* file_name) {
    FILE* file = fopen(file_name, "r");
    char buff[113];
    while (fgets(buff, 113, file) != 0) {
        if (strstr(buff, "char ") == NULL) continue;
        *(glyphs + glyphs_count) = parse_glyph(buff);
        //print_glyph(glyphs + glyphs_count);
        glyphs_count++;
    };
    fclose(file);
    return 0;
}