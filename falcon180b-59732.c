//Falcon-180B DATASET v1.0 Category: Pixel Art Generator ; Style: retro
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define WIDTH 80
#define HEIGHT 25
#define CHAR_WIDTH 8
#define CHAR_HEIGHT 8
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
    {0, 0, 255},
    {255, 255, 0},
    {255, 0, 255},
    {0, 255, 255},
    {255, 128, 0},
    {0, 128, 255},
    {128, 0, 255},
    {255, 0, 128},
    {0, 255, 128},
    {128, 128, 0},
    {128, 0, 0},
    {0, 128, 0},
    {255, 255, 255}
};

void init_colors() {
    srand(time(NULL));
    for (int i = 0; i < MAX_COLORS; i++) {
        colors[i].r = rand() % 256;
        colors[i].g = rand() % 256;
        colors[i].b = rand() % 256;
    }
}

void draw_pixel(int x, int y, Color color) {
    printf("\x1b[38;2;%d;%d;%dm ", color.r, color.g, color.b);
    printf("\x1b[48;2;%d;%d;%dm\x1b[0m", color.r, color.g, color.b);
}

int main() {
    init_colors();

    for (int y = 0; y < HEIGHT; y++) {
        for (int x = 0; x < WIDTH; x++) {
            int index = rand() % MAX_COLORS;
            Color color = colors[index];
            draw_pixel(x * CHAR_WIDTH, y * CHAR_HEIGHT, color);
        }
    }

    return 0;
}