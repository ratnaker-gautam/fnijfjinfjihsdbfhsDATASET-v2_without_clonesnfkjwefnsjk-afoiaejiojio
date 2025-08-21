//Falcon-180B DATASET v1.0 Category: Pixel Art Generator ; Style: cheerful
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define WIDTH 80
#define HEIGHT 25
#define MAX_COLORS 256

typedef struct {
    int r;
    int g;
    int b;
} color_t;

void init_colors() {
    srand(time(NULL));
    color_t colors[MAX_COLORS];
    for (int i = 0; i < MAX_COLORS; i++) {
        colors[i].r = rand() % 256;
        colors[i].g = rand() % 256;
        colors[i].b = rand() % 256;
    }
    printf("Initializing colors...\n");
    for (int i = 0; i < MAX_COLORS; i++) {
        printf("Color %d: (%d, %d, %d)\n", i, colors[i].r, colors[i].g, colors[i].b);
    }
}

void draw_pixel(int x, int y, color_t color) {
    printf("\x1b[38;2;%d;%d;%dm ", color.r, color.g, color.b);
    printf("\x1b[48;2;%d;%d;%dm ", color.r, color.g, color.b);
    printf("\x1b[0m");
}

void generate_art(int width, int height, color_t *palette, int num_colors) {
    int x, y;
    for (y = 0; y < height; y++) {
        for (x = 0; x < width; x++) {
            int color_index = rand() % num_colors;
            color_t color = palette[color_index];
            draw_pixel(x, y, color);
        }
    }
}

int main() {
    init_colors();

    color_t *palette = malloc(MAX_COLORS * sizeof(color_t));
    for (int i = 0; i < MAX_COLORS; i++) {
        palette[i] = (color_t) {.r = rand() % 256,.g = rand() % 256,.b = rand() % 256 };
    }

    generate_art(WIDTH, HEIGHT, palette, MAX_COLORS);

    free(palette);

    return 0;
}