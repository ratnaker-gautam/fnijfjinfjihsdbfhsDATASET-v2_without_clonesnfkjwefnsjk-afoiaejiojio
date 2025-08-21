//GEMINI-pro DATASET v1.0 Category: Color Code Converter ; Style: beginner-friendly
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

typedef struct color {
    char *name;
    int red;
    int green;
    int blue;
} color;

color colors[] = {
    {"red", 255, 0, 0},
    {"green", 0, 255, 0},
    {"blue", 0, 0, 255},
    {"black", 0, 0, 0},
    {"white", 255, 255, 255},
    {"yellow", 255, 255, 0},
    {"cyan", 0, 255, 255},
    {"magenta", 255, 0, 255},
    {"gray", 128, 128, 128},
    {"darkgray", 64, 64, 64},
    {"lightgray", 192, 192, 192},
};

int num_colors = sizeof(colors) / sizeof(color);

void print_color(color *c) {
    printf("%s: %d %d %d\n", c->name, c->red, c->green, c->blue);
}

int main() {
    char *color_name = "red";
    color *c = NULL;

    for (int i = 0; i < num_colors; i++) {
        if (strcmp(color_name, colors[i].name) == 0) {
            c = &colors[i];
            break;
        }
    }

    if (c != NULL) {
        print_color(c);
    } else {
        printf("Invalid color name: %s\n", color_name);
    }

    return 0;
}