//Falcon-180B DATASET v1.0 Category: Pixel Art Generator ; Style: paranoid
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define WIDTH 80
#define HEIGHT 25
#define MAX_COLORS 16

typedef struct {
    int r;
    int g;
    int b;
} Color;

Color colors[MAX_COLORS] = {
    {0, 0, 0},
    {255, 0, 0},
    {0, 255, 0},
    {255, 255, 0},
    {0, 0, 255},
    {255, 0, 255},
    {0, 255, 255},
    {255, 255, 255},
    {128, 0, 0},
    {0, 128, 0},
    {128, 128, 0},
    {0, 0, 128},
    {128, 0, 128},
    {0, 128, 128},
    {128, 128, 128},
    {64, 64, 64}
};

void generate_palette(Color palette[MAX_COLORS]) {
    srand(time(NULL));

    for (int i = 0; i < MAX_COLORS; i++) {
        palette[i].r = rand() % 256;
        palette[i].g = rand() % 256;
        palette[i].b = rand() % 256;
    }
}

void print_pixel(int x, int y, Color color) {
    printf("\033[38;2;%d;%d;%dm ", color.r, color.g, color.b);
}

void print_pixels(int x, int y, int width, int height, Color color) {
    for (int i = 0; i < height; i++) {
        for (int j = 0; j < width; j++) {
            print_pixel(x + j, y + i, color);
        }
        printf("\033[0m\n");
    }
}

int main() {
    Color palette[MAX_COLORS];
    generate_palette(palette);

    int width = WIDTH;
    int height = HEIGHT;

    for (int i = 0; i < height; i++) {
        for (int j = 0; j < width; j++) {
            int color_index = rand() % MAX_COLORS;
            Color color = palette[color_index];

            print_pixels(j * 2, i * 2, 2, 2, color);
        }
    }

    return 0;
}