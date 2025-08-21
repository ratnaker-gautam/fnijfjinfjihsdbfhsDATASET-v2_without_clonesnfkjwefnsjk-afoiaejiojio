//Falcon2-11B DATASET v1.0 Category: Fractal Generation ; Style: configurable
#include <stdio.h>
#include <stdlib.h>
#include <math.h>
#include <time.h>

#define MAX_ITERATIONS 1000
#define BOUNDS 2

int main() {
    int width = 800;
    int height = 600;
    int iterations = MAX_ITERATIONS;
    double cx = 0.5;
    double cy = 0.0;
    double max_x = 2.0;
    double max_y = 2.0;
    int *image = malloc(width * height * sizeof(int));
    int i, j;
    srand(time(NULL));

    for (i = 0; i < width; i++) {
        for (j = 0; j < height; j++) {
            double x = (double) i - cx;
            double y = (double) j - cy;
            int count = 0;
            double zx = x;
            double zy = y;
            double z = 0.0;

            for (int k = 0; k < iterations; k++) {
                zx = zx * zx - zy * zy + x;
                zy = 2.0 * zx * zy + y;
                if (zx * zx + zy * zy >= BOUNDS) {
                    break;
                }
                count++;
            }
            image[i * height + j] = count;
        }
    }

    for (i = 0; i < width; i++) {
        for (j = 0; j < height; j++) {
            if (image[i * height + j] == 0) {
                image[i * height + j] = 0;
            } else if (image[i * height + j] < 0) {
                image[i * height + j] = 0;
            } else {
                image[i * height + j] = 255;
            }
        }
    }

    printf("width: %d\n", width);
    printf("height: %d\n", height);
    printf("iterations: %d\n", iterations);
    printf("cx: %.5f\n", cx);
    printf("cy: %.5f\n", cy);
    printf("max_x: %.5f\n", max_x);
    printf("max_y: %.5f\n", max_y);
    printf("size of image: %d\n", width * height * sizeof(int));

    for (i = 0; i < height; i++) {
        for (j = 0; j < width; j++) {
            printf("%3d", image[i * height + j]);
        }
        printf("\n");
    }

    free(image);
    return 0;
}