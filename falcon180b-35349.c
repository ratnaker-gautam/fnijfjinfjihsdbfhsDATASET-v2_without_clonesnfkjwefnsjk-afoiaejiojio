//Falcon-180B DATASET v1.0 Category: Pixel Art Generator ; Style: optimized
#include <stdio.h>
#include <stdlib.h>
#include <time.h>
#include <math.h>

#define WIDTH 800
#define HEIGHT 600
#define MAX_COLORS 256

typedef struct {
    int r;
    int g;
    int b;
} Color;

Color palette[MAX_COLORS];
int num_colors = 0;

void init_palette() {
    int i;
    for (i = 0; i < MAX_COLORS; i++) {
        palette[i].r = rand() % 256;
        palette[i].g = rand() % 256;
        palette[i].b = rand() % 256;
    }
    num_colors = MAX_COLORS;
}

void generate_art() {
    int i, j;
    for (i = 0; i < HEIGHT; i++) {
        for (j = 0; j < WIDTH; j++) {
            int color_index = rand() % num_colors;
            int x = j * (WIDTH / num_colors) + color_index * 5;
            int y = i * (HEIGHT / num_colors) + color_index * 5;
            putpixel(x, y, palette[color_index].r, palette[color_index].g, palette[color_index].b);
        }
    }
}

void putpixel(int x, int y, int r, int g, int b) {
    int index = (y * WIDTH + x) * 3;
    printf("%c%c%c", r, g, b);
}

int main() {
    srand(time(NULL));
    init_palette();
    generate_art();
    return 0;
}