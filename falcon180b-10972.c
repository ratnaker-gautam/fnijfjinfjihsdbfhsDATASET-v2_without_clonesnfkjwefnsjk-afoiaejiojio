//Falcon-180B DATASET v1.0 Category: Fractal Generation ; Style: distributed
#include <stdio.h>
#include <stdlib.h>
#include <math.h>

#define MAX_ITER 1000
#define MAX_WIDTH 1024
#define MAX_HEIGHT 768

typedef struct {
    int x, y;
} Point;

typedef struct {
    Point min;
    Point max;
} Bounds;

void fractal(int x, int y, int width, int height, int max_iter) {
    double real = -2.0 + (double)x / (double)width;
    double imag = -1.5 + (double)y / (double)height;
    int iter = 0;
    while (iter < max_iter && pow(pow(real, 2.0) + pow(imag, 2.0), 0.5) < 2.0) {
        double temp_real = pow(real, 2.0) - pow(imag, 2.0) + (double)x / (double)width;
        double temp_imag = 2.0 * real * imag + (double)y / (double)height;
        real = temp_real;
        imag = temp_imag;
        iter++;
    }
    if (iter == max_iter) {
        printf("(%d,%d) ", x, y);
    }
}

int main(int argc, char *argv[]) {
    int width = MAX_WIDTH;
    int height = MAX_HEIGHT;
    int max_iter = MAX_ITER;

    if (argc > 1) {
        width = atoi(argv[1]);
    }
    if (argc > 2) {
        height = atoi(argv[2]);
    }
    if (argc > 3) {
        max_iter = atoi(argv[3]);
    }

    Bounds bounds;
    bounds.min.x = -2.0;
    bounds.min.y = -1.5;
    bounds.max.x = 1.0;
    bounds.max.y = 1.5;

    double scale_x = (bounds.max.x - bounds.min.x) / (double)width;
    double scale_y = (bounds.max.y - bounds.min.y) / (double)height;

    for (int y = 0; y < height; y++) {
        for (int x = 0; x < width; x++) {
            double real = bounds.min.x + x * scale_x;
            double imag = bounds.min.y + y * scale_y;
            fractal(x, y, width, height, max_iter);
        }
    }

    return 0;
}