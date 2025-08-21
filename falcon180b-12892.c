//Falcon-180B DATASET v1.0 Category: Fractal Generation ; Style: genious
#include <stdio.h>
#include <stdlib.h>
#include <math.h>

#define WIDTH 800
#define HEIGHT 600
#define MAX_ITER 1000

int main() {
    int i, j, k, iter;
    double x, y, zx, zy, c;
    double *data = malloc(WIDTH * HEIGHT * sizeof(double));

    for (i = 0; i < HEIGHT; i++) {
        for (j = 0; j < WIDTH; j++) {
            x = (double)j / WIDTH * 3.0 - 2.0;
            y = (double)i / HEIGHT * 2.0 - 1.0;
            zx = zy = 0.0;
            c = x + y * 1i;

            for (iter = 0; iter < MAX_ITER; iter++) {
                zx = zx * zx - zy * zy + c;
                zy = 2.0 * zx * zy + c;

                if (zx * zx + zy * zy > 4.0) {
                    break;
                }
            }

            if (iter == MAX_ITER) {
                data[i * WIDTH + j] = 0.0;
            } else {
                data[i * WIDTH + j] = iter / (double)MAX_ITER;
            }
        }
    }

    FILE *fp = fopen("fractal.pgm", "wb");
    if (fp == NULL) {
        printf("Error: could not open output file.\n");
        exit(1);
    }

    fprintf(fp, "P5\n%d %d\n255\n", WIDTH, HEIGHT);

    for (i = 0; i < HEIGHT; i++) {
        fwrite(data + i * WIDTH, sizeof(double), WIDTH, fp);
    }

    fclose(fp);

    free(data);

    return 0;
}