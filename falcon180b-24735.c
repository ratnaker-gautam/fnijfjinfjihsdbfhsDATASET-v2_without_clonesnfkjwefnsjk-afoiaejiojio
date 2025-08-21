//Falcon-180B DATASET v1.0 Category: Pixel Art Generator ; Style: rigorous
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
int num_colors;

void init_palette() {
    srand(time(NULL));
    for (int i = 0; i < MAX_COLORS; i++) {
        palette[i].r = rand() % 256;
        palette[i].g = rand() % 256;
        palette[i].b = rand() % 256;
    }
    num_colors = MAX_COLORS;
}

void set_palette(int colors) {
    num_colors = colors;
    for (int i = 0; i < num_colors; i++) {
        palette[i].r = i * 8;
        palette[i].g = i * 8;
        palette[i].b = i * 8;
    }
}

void draw_pixel(int x, int y, Color color) {
    int index = y * WIDTH + x;
    printf("%c%c%c", color.r, color.g, color.b);
}

int main() {
    init_palette();
    set_palette(8);

    for (int y = 0; y < HEIGHT; y++) {
        for (int x = 0; x < WIDTH; x++) {
            Color color = palette[y % num_colors];
            draw_pixel(x, y, color);
        }
        printf("\n");
    }

    return 0;
}