#ifndef GLYPH
#define GLYPH

typedef struct glyph {
    char id;
    int x;
    int y;
    int width;
    int height;
    int xoffset;
    int yoffset;
    int xadvance;
    int page;
    int chnl;
} glyph;

glyph parse_glyph(const char* str);
void print_glyph(const glyph* g);
int load_font(char* file_name);

#endif