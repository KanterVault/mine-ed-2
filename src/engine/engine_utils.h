#ifndef ENGINE_UTILS
#define ENGINE_UTILS

#include <stdio.h>
#include <stdlib.h>
#include <stdint.h>

char* wchar_to_char(const wchar_t* wide);
wchar_t* char_to_wchar(const char* narrow);
void print(const char* text);
void test_grid();
void free_camera();
void third_person_camera();

// Записывает codepoint в UTF-8, возвращает кол-во записанных байт
int codepoint_to_utf8(uint32_t cp, char *out);
// Декодирует строку вида \uXXXX в UTF-8
char *decode_unicode_escapes(const char *input);

void print_utf8(const char* str);

// \uXXXX -> UTF-8
static int codepoint_to_utf8_parse(unsigned int cp, char* out);
char* decode_unicode_escapes_parse(const char* src);


#endif