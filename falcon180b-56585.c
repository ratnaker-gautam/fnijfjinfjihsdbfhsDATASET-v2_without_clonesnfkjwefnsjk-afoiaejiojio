//Falcon-180B DATASET v1.0 Category: Fractal Generation ; Style: immersive
#include <stdio.h>
#include <stdlib.h>
#include <math.h>
#define WIDTH 800
#define HEIGHT 800
#define MAX_ITERATIONS 1000

typedef struct {
    int x;
    int y;
} Point;

int isInside(Point point, int xmin, int ymin, int xmax, int ymax) {
    if (point.x >= xmin && point.x <= xmax && point.y >= ymin && point.y <= ymax) {
        return 1;
    }
    return 0;
}

int iterate(int x, int y, int maxIterations, double threshold) {
    double real = 0.0;
    double imag = 0.0;
    int i;

    for (i = 0; i < maxIterations; i++) {
        double tempReal = real * real - imag * imag + x;
        double tempImag = 2.0 * real * imag + y;
        real = tempReal;
        imag = tempImag;

        if (real * real + imag * imag > threshold) {
            return i;
        }
    }

    return maxIterations;
}

void drawFractal(int xmin, int ymin, int xmax, int ymax, double threshold) {
    FILE *fp = fopen("fractal.ppm", "wb");
    fprintf(fp, "P6\n%d %d\n%d\n", WIDTH, HEIGHT, 255);

    int i, j;
    for (i = 0; i < HEIGHT; i++) {
        for (j = 0; j < WIDTH; j++) {
            Point p = {j, i};
            int iterations = iterate(j, i, MAX_ITERATIONS, threshold);
            double color = iterations / (double)MAX_ITERATIONS;

            fprintf(fp, "%d %d %d ", (int)(255.0 * color), (int)(255.0 * color), (int)(255.0 * color));
        }
    }

    fclose(fp);
}

int main() {
    double threshold = 4.0;
    drawFractal(-2.0, -1.5, 1.0, 1.5, threshold);

    return 0;
}