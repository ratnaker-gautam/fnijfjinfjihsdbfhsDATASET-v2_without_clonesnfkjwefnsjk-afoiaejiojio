//Falcon-180B DATASET v1.0 Category: Pixel Art Generator ; Style: systematic
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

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

void set_pixel(int x, int y, int color_index) {
    if (x >= 0 && x < WIDTH && y >= 0 && y < HEIGHT) {
        int r = palette[color_index].r;
        int g = palette[color_index].g;
        int b = palette[color_index].b;

        printf("SetPixel(%d, %d, %d, %d, %d, %d);\n", x, y, r, g, b, 255);
    }
}

int main() {
    init_palette();

    int x, y;
    for (y = 0; y < HEIGHT; y++) {
        for (x = 0; x < WIDTH; x++) {
            int color_index = rand() % num_colors;
            set_pixel(x, y, color_index);
        }
    }

    return 0;
}