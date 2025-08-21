//Falcon-180B DATASET v1.0 Category: Fractal Generation ; Style: asynchronous
#include <stdlib.h>
#include <stdio.h>
#include <stdint.h>
#include <math.h>

#define WIDTH 800
#define HEIGHT 600
#define MAX_DEPTH 100
#define COLOR_MAP_SIZE 256

// Color map for fractal generation
uint8_t color_map[COLOR_MAP_SIZE];

void init_color_map() {
    for (int i = 0; i < COLOR_MAP_SIZE; i++) {
        double r = (double)i / COLOR_MAP_SIZE;
        double g = 0.0;
        double b = 1.0 - r;
        color_map[i] = (uint8_t)(255 * r) << 16 | (uint8_t)(255 * g) << 8 | (uint8_t)(255 * b);
    }
}

void fractal_thread(int x, int y, int depth) {
    if (depth == 0) {
        uint8_t color = color_map[(y * WIDTH + x) % COLOR_MAP_SIZE];
        printf("%c%c%c", (color >> 16) & 0xFF, (color >> 8) & 0xFF, color & 0xFF);
        return;
    }

    int n = rand() % 5 + 2;
    double angle = 2 * M_PI / n;

    for (int i = 0; i < n; i++) {
        int nx = x + (int)(cos(i * angle) * 10.0);
        int ny = y + (int)(sin(i * angle) * 10.0);
        fractal_thread(nx, ny, depth - 1);
    }
}

int main() {
    srand(time(NULL));
    init_color_map();

    for (int y = 0; y < HEIGHT; y++) {
        for (int x = 0; x < WIDTH; x++) {
            fractal_thread(x, y, MAX_DEPTH);
        }
    }

    return 0;
}