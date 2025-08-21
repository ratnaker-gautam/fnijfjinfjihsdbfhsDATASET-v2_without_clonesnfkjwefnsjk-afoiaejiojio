//Falcon-180B DATASET v1.0 Category: Fractal Generation ; Style: mind-bending
#include <stdio.h>
#include <stdlib.h>
#include <math.h>

#define WIDTH 800
#define HEIGHT 600
#define MAX_ITERATIONS 1000
#define THRESHOLD 4.0

int main() {
    int i, j;
    double xmin, xmax, ymin, ymax, x, y, zx, zy, cx, cy;
    double *data = calloc(WIDTH * HEIGHT, sizeof(double));

    xmin = -2.0;
    xmax = 1.0;
    ymin = -1.5;
    ymax = 1.5;

    for (i = 0; i < HEIGHT; i++) {
        y = ymin + (double)i / (double)(HEIGHT - 1) * (ymax - ymin);
        for (j = 0; j < WIDTH; j++) {
            x = xmin + (double)j / (double)(WIDTH - 1) * (xmax - xmin);
            zx = zy = 0.0;
            cx = cy = x + y * 1i;
            int iterations = 0;

            while (iterations < MAX_ITERATIONS && (zx * zx + zy * zy) < THRESHOLD) {
                zx = zx * zx - zy * zy + cx;
                zy = 2.0 * zx * zy + cy;
                iterations++;
            }

            if (iterations == MAX_ITERATIONS) {
                data[i * WIDTH + j] = 0.0;
            } else {
                data[i * WIDTH + j] = iterations / (double)MAX_ITERATIONS;
            }
        }
    }

    FILE *fp = fopen("fractal.pgm", "wb");
    fprintf(fp, "P5\n%d %d\n%d\n", WIDTH, HEIGHT, 255);

    for (i = 0; i < HEIGHT; i++) {
        for (j = 0; j < WIDTH; j++) {
            fprintf(fp, "%c", data[i * WIDTH + j] * 255);
        }
    }

    fclose(fp);

    return 0;
}