//Falcon-180B DATASET v1.0 Category: Fractal Generation ; Style: configurable
#include <stdio.h>
#include <stdlib.h>
#include <math.h>

#define WIDTH 800
#define HEIGHT 600
#define MAX_ITERATIONS 1000
#define ZOOM 1.5
#define THRESHOLD 4.0

typedef struct {
    int x, y;
} Point;

void draw_fractal(int x1, int y1, int x2, int y2) {
    int x = x1, y = y1;
    int dx = x2 - x1, dy = y2 - y1;
    int steps = 0;

    while (steps < MAX_ITERATIONS && dx!= 0 && dy!= 0) {
        if (dx == dy) {
            x += dx;
            y += dy;
        } else if (dx > dy) {
            y += dy;
            dy += dx - 2 * dy;
        } else {
            x += dx;
            dx += dy - 2 * dx;
        }
        steps++;
    }

    if (steps >= MAX_ITERATIONS) {
        printf("%.2f, %.2f -> %.2f, %.2f\n", x1, y1, x, y);
    }
}

void generate_fractal(int x1, int y1, int x2, int y2, int zoom) {
    int new_x1 = x1 / zoom, new_y1 = y1 / zoom;
    int new_x2 = x2 / zoom, new_y2 = y2 / zoom;

    for (int i = 0; i < zoom; i++) {
        for (int j = 0; j < zoom; j++) {
            draw_fractal(new_x1 * zoom + i, new_y1 * zoom + j, new_x2 * zoom + i, new_y2 * zoom + j);
        }
    }
}

int main() {
    int x1 = -2, y1 = -1;
    int x2 = 1, y2 = 1;

    printf("Generating fractal with parameters:\n");
    printf("x1 = %.2f, y1 = %.2f\n", x1, y1);
    printf("x2 = %.2f, y2 = %.2f\n", x2, y2);

    generate_fractal(x1, y1, x2, y2, ZOOM);

    return 0;
}