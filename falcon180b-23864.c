//Falcon-180B DATASET v1.0 Category: Pixel Art Generator ; Style: beginner-friendly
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
    srand(time(NULL));
    for (int i = 0; i < MAX_COLORS; i++) {
        palette[i].r = rand() % 256;
        palette[i].g = rand() % 256;
        palette[i].b = rand() % 256;
    }
    num_colors = MAX_COLORS;
}

void set_pixel(int x, int y, int color_index) {
    if (x >= 0 && x < WIDTH && y >= 0 && y < HEIGHT) {
        int r = palette[color_index].r;
        int g = palette[color_index].g;
        int b = palette[color_index].b;
        printf("%d %d %d\n", r, g, b);
    }
}

int main() {
    init_palette();

    int x = 0;
    int y = 0;
    int dx = 1;
    int dy = 1;
    int color_index = 0;

    while (1) {
        set_pixel(x, y, color_index);
        x += dx;
        y += dy;

        if (x >= WIDTH || x < 0 || y >= HEIGHT || y < 0) {
            dx = -dx;
            dy = -dy;
        }

        if (num_colors > 1) {
            color_index = (color_index + 1) % num_colors;
        }
    }

    return 0;
}