//Falcon-180B DATASET v1.0 Category: Fractal Generation ; Style: future-proof
#include <stdio.h>
#include <stdlib.h>
#include <math.h>
#include <time.h>

#define MAX_DEPTH 100
#define WIDTH 1024
#define HEIGHT 768
#define MAX_ITERATIONS 1000
#define MIN_DISTANCE 0.0001
#define COLOR_MAP_SIZE 256

typedef struct {
    int x, y;
} Vector2;

typedef struct {
    double x, y;
} Vector3;

typedef struct {
    int r, g, b;
} Color;

void fractal(int x, int y, int depth) {
    Vector3 c = {0, 0, 0};
    Vector3 z = {0, 0, 0};
    for (int i = 0; i < depth; i++) {
        double r = rand() / (double)RAND_MAX;
        double theta = 2 * M_PI * r;
        c.x = cos(theta);
        c.y = sin(theta);
        z.x = c.x * z.x - c.y * z.y + c.x;
        z.y = c.x * z.y + c.y * z.x + c.y;
    }
    double distance = sqrt(z.x * z.x + z.y * z.y);
    if (distance > MIN_DISTANCE) {
        int r = (int)((depth * COLOR_MAP_SIZE) / MAX_DEPTH);
        int g = (int)((depth * COLOR_MAP_SIZE) / MAX_DEPTH);
        int b = (int)((depth * COLOR_MAP_SIZE) / MAX_DEPTH);
        Color color = {r, g, b};
        putpixel(x, y, color);
    }
}

void generateFractal() {
    srand(time(NULL));
    for (int y = 0; y < HEIGHT; y++) {
        for (int x = 0; x < WIDTH; x++) {
            fractal(x, y, rand() % MAX_DEPTH + 1);
        }
    }
}

void putpixel(int x, int y, Color color) {
    int index = y * WIDTH + x;
    if (index >= 0 && index < WIDTH * HEIGHT) {
        printf("%d,%d,%d\n", color.r, color.g, color.b);
    }
}

int main() {
    generateFractal();
    return 0;
}