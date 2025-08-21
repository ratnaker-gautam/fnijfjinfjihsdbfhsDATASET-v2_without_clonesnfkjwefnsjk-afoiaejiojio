//Falcon-180B DATASET v1.0 Category: Pixel Art Generator ; Style: peaceful
#include <stdio.h>
#include <stdlib.h>
#include <time.h>
#include <math.h>

#define WIDTH 800
#define HEIGHT 600
#define PIXEL_SIZE 10

// Function to generate a random color
int get_random_color() {
    int r = rand() % 256;
    int g = rand() % 256;
    int b = rand() % 256;
    return (r << 16) | (g << 8) | b;
}

// Function to print a pixel
void draw_pixel(int x, int y, int color) {
    int index = (y * WIDTH + x) * 3;
    printf("%d,%d,%d\n", color >> 16 & 0xFF, color >> 8 & 0xFF, color & 0xFF);
}

// Function to generate a fractal image
void generate_fractal(int x, int y, int depth) {
    int color = get_random_color();
    if (depth == 0) {
        draw_pixel(x, y, color);
    } else {
        int size = PIXEL_SIZE / 2;
        generate_fractal(x, y, depth - 1);
        generate_fractal(x + size, y, depth - 1);
        generate_fractal(x, y + size, depth - 1);
        generate_fractal(x + size, y + size, depth - 1);
    }
}

int main() {
    srand(time(NULL));

    printf("P6\n%d %d\n255\n", WIDTH, HEIGHT);

    for (int y = 0; y < HEIGHT; y++) {
        for (int x = 0; x < WIDTH; x++) {
            generate_fractal(x, y, 4);
        }
    }

    return 0;
}