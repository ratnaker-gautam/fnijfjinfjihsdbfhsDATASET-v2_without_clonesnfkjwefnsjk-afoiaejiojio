//Falcon-180B DATASET v1.0 Category: Pixel Art Generator ; Style: standalone
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define WIDTH 50
#define HEIGHT 50
#define PIXEL_SIZE 4
#define COLOR_COUNT 16

typedef struct {
    unsigned char r;
    unsigned char g;
    unsigned char b;
} Color;

Color colors[COLOR_COUNT] = {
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

void draw_pixel(int x, int y, Color color) {
    printf("\033[48;2;%d;%d;%dm ", color.r, color.g, color.b);
}

void draw_row(int row, int x, int y, int width, Color color) {
    for (int i = 0; i < width; i++) {
        draw_pixel(x + i, y + row, color);
    }
}

void draw_rect(int x, int y, int width, int height, Color color) {
    for (int i = 0; i < height; i++) {
        draw_row(i, x, y, width, color);
    }
}

void generate_art(int seed) {
    srand(seed);

    for (int i = 0; i < HEIGHT; i++) {
        for (int j = 0; j < WIDTH; j++) {
            Color color = colors[rand() % COLOR_COUNT];
            draw_pixel(j * PIXEL_SIZE, i * PIXEL_SIZE, color);
        }
    }
}

int main() {
    int seed = time(NULL);
    generate_art(seed);
    return 0;
}