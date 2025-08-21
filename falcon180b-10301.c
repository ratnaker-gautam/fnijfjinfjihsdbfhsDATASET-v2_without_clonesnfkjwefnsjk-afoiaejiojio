//Falcon-180B DATASET v1.0 Category: Color Code Converter ; Style: statistical
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>

#define MAX_CODE_LENGTH 7
#define MAX_COLOR_NAMES 256

typedef struct {
    char *name;
    char code[MAX_CODE_LENGTH + 1];
} Color;

Color colors[MAX_COLOR_NAMES];
int num_colors = 0;

void add_color(char *name, char *code) {
    if (num_colors >= MAX_COLOR_NAMES) {
        fprintf(stderr, "Too many colors defined.\n");
        exit(1);
    }

    strcpy(colors[num_colors].name, name);
    strcpy(colors[num_colors].code, code);

    num_colors++;
}

int main(int argc, char *argv[]) {
    if (argc < 2) {
        fprintf(stderr, "Usage: %s <color_name>\n", argv[0]);
        return 1;
    }

    char *color_name = argv[1];
    Color *color = NULL;

    for (int i = 0; i < num_colors; i++) {
        if (strcmp(colors[i].name, color_name) == 0) {
            color = &colors[i];
            break;
        }
    }

    if (color == NULL) {
        fprintf(stderr, "Color '%s' not found.\n", color_name);
        return 1;
    }

    printf("Color code for '%s':\n", color_name);
    printf("RGB: %s\n", color->code);
    printf("Hex: #%s\n", color->code);
    printf("HSL: %s\n", color->code);

    return 0;
}