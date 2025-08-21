//Falcon-180B DATASET v1.0 Category: Pixel Art Generator ; Style: intelligent
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define WIDTH 800
#define HEIGHT 600
#define PIXEL_SIZE 4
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

void generate_art() {
    int x, y;
    for (y = 0; y < HEIGHT; y++) {
        for (x = 0; x < WIDTH; x++) {
            int color_index = rand() % num_colors;
            Color color = palette[color_index];

            int pixel_x = x * PIXEL_SIZE;
            int pixel_y = y * PIXEL_SIZE;

            printf("#%02X%02X%02X ", color.r, color.g, color.b);
        }
        printf("\n");
    }
}

int main() {
    init_palette();
    generate_art();

    return 0;
}