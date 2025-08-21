//Falcon-180B DATASET v1.0 Category: Pixel Art Generator ; Style: dynamic
#include <stdio.h>
#include <stdlib.h>
#include <time.h>
#include <math.h>

#define WIDTH 800
#define HEIGHT 600
#define PIXEL_SIZE 5
#define NUM_COLORS 8

typedef struct {
    int x, y;
} Point;

typedef struct {
    int r, g, b;
} Color;

Color colors[NUM_COLORS] = {
    {255, 0, 0},
    {0, 255, 0},
    {0, 0, 255},
    {255, 255, 0},
    {255, 0, 255},
    {0, 255, 255},
    {255, 0, 0},
    {0, 255, 0}
};

void draw_pixel(int x, int y, Color color) {
    int index = y * WIDTH + x;
    if (x >= 0 && y >= 0 && x < WIDTH && y < HEIGHT) {
        int r = color.r * 255 / 31;
        int g = color.g * 255 / 31;
        int b = color.b * 255 / 31;
        printf("\033[38;2;%d;%d;%dm ", r, g, b);
    }
}

void generate_art(int width, int height, int num_colors) {
    srand(time(0));
    Color palette[num_colors];
    for (int i = 0; i < num_colors; i++) {
        palette[i].r = rand() % 31;
        palette[i].g = rand() % 31;
        palette[i].b = rand() % 31;
    }
    for (int y = 0; y < height; y++) {
        for (int x = 0; x < width; x++) {
            int color_index = rand() % num_colors;
            draw_pixel(x * PIXEL_SIZE, y * PIXEL_SIZE, palette[color_index]);
        }
    }
}

int main() {
    generate_art(WIDTH, HEIGHT, NUM_COLORS);
    return 0;
}