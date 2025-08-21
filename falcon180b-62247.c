//Falcon-180B DATASET v1.0 Category: Pixel Art Generator ; Style: ephemeral
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define WIDTH 80
#define HEIGHT 25
#define PIXEL_SIZE 4
#define COLOR_PALETTE_SIZE 16
#define MAX_COLOR_VALUE 15

typedef struct {
    int r;
    int g;
    int b;
} Color;

Color color_palette[COLOR_PALETTE_SIZE] = {
    {0, 0, 0}, // black
    {0, 0, 1}, // blue
    {0, 1, 0}, // green
    {0, 1, 1}, // cyan
    {1, 0, 0}, // red
    {1, 0, 1}, // magenta
    {1, 1, 0}, // yellow
    {1, 1, 1}, // white
    {1, 0, 0}, // dark red
    {0, 1, 0}, // dark green
    {0, 0, 1}, // dark blue
    {1, 1, 0}, // yellow
    {0, 1, 1}, // turquoise
    {1, 0, 1}, // pink
    {1, 1, 1}, // light gray
    {0, 0, 0}  // transparent
};

int generate_random_color() {
    return rand() % COLOR_PALETTE_SIZE;
}

void print_pixel(int x, int y, Color color) {
    int offset = (y * WIDTH + x) * PIXEL_SIZE;
    printf("\x1b[38;2;%d;%d;%dm\x1b[0m", color.r, color.g, color.b);
}

int main() {
    srand(time(NULL));

    for (int y = 0; y < HEIGHT; y++) {
        for (int x = 0; x < WIDTH; x++) {
            int color_index = generate_random_color();
            Color color = color_palette[color_index];
            print_pixel(x, y, color);
        }
        printf("\n");
    }

    return 0;
}