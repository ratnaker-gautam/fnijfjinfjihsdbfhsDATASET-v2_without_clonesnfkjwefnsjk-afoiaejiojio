//MISTRAL-7B DATASET v1.0 Category: Text to ASCII art generator ; Style: Romeo and Juliet
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_CHAR 128
#define ROMEO "R O M E O"
#define JULIET "J U L I E T"

typedef struct {
    char name[MAX_CHAR];
    int rgb[3];
} Color;

Color romeo_colors[] = {
    {"BLOOD", {255, 0, 0}},
    {"LOVE", {255, 0, 255}},
    {"LIPS", {255, 165, 0}},
    {"TEARS", {0, 0, 255}},
    {"HEART", {255, 0, 255}}
};

Color juliet_colors[] = {
    {"BLOOD", {255, 0, 0}},
    {"LOVE", {255, 0, 255}},
    {"LIPS", {255, 165, 0}},
    {"TEARS", {0, 0, 255}},
    {"HEART", {255, 0, 255}}
};

void print_ascii_char(char c, int x, int y, Color *color) {
    printf("\033[%d;%d;%dm%c\033[0m", y, x, color->rgb[0], c);
}

void print_ascii_string(char *str, int x, int y, Color *color) {
    int len = strlen(str);
    for (int i = 0; i < len; i++) {
        print_ascii_char(str[i], x + i, y, color);
    }
}

void print_romeo(int x, int y) {
    Color *romeo_color = NULL;

    for (int i = 0; i < sizeof(romeo_colors) / sizeof(Color); i++) {
        if (strcmp(romeo_colors[i].name, "HEART") == 0) {
            romeo_color = &romeo_colors[i];
            break;
        }
    }

    print_ascii_string(ROMEO, x, y, romeo_color);
}

void print_juliet(int x, int y) {
    Color *juliet_color = NULL;

    for (int i = 0; i < sizeof(juliet_colors) / sizeof(Color); i++) {
        if (strcmp(juliet_colors[i].name, "HEART") == 0) {
            juliet_color = &juliet_colors[i];
            break;
        }
    }

    print_ascii_string(JULIET, x + 10, y, juliet_color);
}

int main() {
    system("clear");
    print_romeo(2, 5);
    print_juliet(15, 5);

    return 0;
}