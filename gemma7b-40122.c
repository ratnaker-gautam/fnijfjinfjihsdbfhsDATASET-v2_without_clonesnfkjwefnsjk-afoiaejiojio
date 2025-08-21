//Gemma-7B DATASET v1.0 Category: Color Code Converter ; Style: Ken Thompson
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_COLORS 16

typedef struct Color {
    char name[20];
    int r, g, b, a;
} Color;

Color colors[MAX_COLORS];

void color_init() {
    int i;
    for (i = 0; i < MAX_COLORS; i++) {
        colors[i].name[0] = '\0';
        colors[i].r = -1;
        colors[i].g = -1;
        colors[i].b = -1;
        colors[i].a = -1;
    }
}

void color_add(char *name, int r, int g, int b, int a) {
    int i;
    for (i = 0; i < MAX_COLORS; i++) {
        if (colors[i].name[0] == '\0') {
            strcpy(colors[i].name, name);
            colors[i].r = r;
            colors[i].g = g;
            colors[i].b = b;
            colors[i].a = a;
            return;
        }
    }

    printf("Error: Color table full!\n");
}

void color_print(Color c) {
    printf("Name: %s\n", c.name);
    printf("R: %d\n", c.r);
    printf("G: %d\n", c.g);
    printf("B: %d\n", c.b);
    printf("A: %d\n", c.a);
}

int main() {
    color_init();
    color_add("Red", 255, 0, 0, 255);
    color_add("Green", 0, 255, 0, 255);
    color_add("Blue", 0, 0, 255, 255);
    color_add("Yellow", 255, 255, 0, 255);

    Color c = colors[0];
    color_print(c);

    return 0;
}