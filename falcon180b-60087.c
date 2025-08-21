//Falcon-180B DATASET v1.0 Category: Color Code Converter ; Style: unmistakable
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>

#define MAX_CODE_LENGTH 7
#define MAX_COLOR_NAMES 256

typedef struct {
    char *name;
    char code[MAX_CODE_LENGTH];
} Color;

Color colors[MAX_COLOR_NAMES];
int num_colors = 0;

void add_color(char *name, char *code) {
    if (num_colors >= MAX_COLOR_NAMES) {
        printf("Error: Too many colors defined.\n");
        exit(1);
    }

    colors[num_colors].name = strdup(name);
    strncpy(colors[num_colors].code, code, MAX_CODE_LENGTH);
    colors[num_colors].code[MAX_CODE_LENGTH - 1] = '\0';

    num_colors++;
}

int main(int argc, char *argv[]) {
    if (argc < 2) {
        printf("Usage: %s <color_name>\n", argv[0]);
        return 1;
    }

    char *color_name = argv[1];
    Color *color = NULL;

    for (int i = 0; i < num_colors; i++) {
        if (strcmp(color_name, colors[i].name) == 0) {
            color = &colors[i];
            break;
        }
    }

    if (color == NULL) {
        printf("Error: Color '%s' not found.\n", color_name);
        return 1;
    }

    printf("Color '%s': %s\n", color_name, color->code);

    return 0;
}