//MISTRAL-7B DATASET v1.0 Category: Fractal Generation ; Style: Donald Knuth
#include <stdio.h>
#include <stdlib.h>
#include <math.h>

typedef struct {
    double x, y;
} point_t;

#define WIDTH 512
#define HEIGHT 512
#define MAX_DEPTH 16
#define MIN_MAG 0.01
#define MAX_MAG 10.0

point_t origin = { 0.0, 0.0 };
point_t previous, current;

void knuth_fractal(int depth, point_t p);

int main() {
    int i, j;
    point_t *buffer;

    buffer = malloc(WIDTH * HEIGHT * sizeof(point_t));

    for (i = 0; i < WIDTH; i++) {
        for (j = 0; j < HEIGHT; j++) {
            current.x = (double)i / WIDTH;
            current.y = (double)j / HEIGHT;
            knuth_fractal(0, current);
            buffer[i + j * WIDTH] = current;
        }
    }

    for (i = 0; i < WIDTH; i++) {
        for (j = 0; j < HEIGHT; j++) {
            printf(" %lf,%lf\n", buffer[i + j * WIDTH].x, buffer[i + j * WIDTH].y);
        }
    }

    free(buffer);
    return 0;
}

void knuth_fractal(int depth, point_t p) {
    point_t new;

    previous = current;
    current = p;

    if (depth > MAX_DEPTH) {
        return;
    }

    new.x = current.x - 2 * current.y;
    new.y = current.x + 2 * current.y;

    new.x *= MIN_MAG + (depth * (MAX_MAG - MIN_MAG) / MAX_DEPTH);
    new.y *= MIN_MAG + (depth * (MAX_MAG - MIN_MAG) / MAX_DEPTH);

    knuth_fractal(depth + 1, new);
}