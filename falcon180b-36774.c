//Falcon-180B DATASET v1.0 Category: Pixel Art Generator ; Style: introspective
#include <stdio.h>
#include <stdlib.h>
#include <math.h>
#include <time.h>

#define WIDTH 800
#define HEIGHT 600
#define MAX_COLORS 256
#define MAX_PIXELS WIDTH * HEIGHT

typedef struct {
    int r, g, b;
} Color;

Color palette[MAX_COLORS];
int num_colors;
int pixels[MAX_PIXELS];

void init_palette() {
    num_colors = 0;
    for (int i = 0; i < MAX_COLORS; i++) {
        palette[i].r = rand() % 256;
        palette[i].g = rand() % 256;
        palette[i].b = rand() % 256;
    }
}

void generate_pixels() {
    srand(time(NULL));
    for (int i = 0; i < MAX_PIXELS; i++) {
        int color_index = rand() % num_colors;
        pixels[i] = color_index;
    }
}

void print_pixels() {
    for (int y = 0; y < HEIGHT; y++) {
        for (int x = 0; x < WIDTH; x++) {
            int index = y * WIDTH + x;
            printf("#%02X%02X%02X ", palette[pixels[index]].r, palette[pixels[index]].g, palette[pixels[index]].b);
        }
        printf("\n");
    }
}

int main() {
    init_palette();
    generate_pixels();
    print_pixels();

    return 0;
}