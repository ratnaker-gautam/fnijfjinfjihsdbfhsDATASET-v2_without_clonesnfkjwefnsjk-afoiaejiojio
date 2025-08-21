//Falcon-180B DATASET v1.0 Category: Fractal Generation ; Style: creative
#include <stdio.h>
#include <math.h>
#include <stdlib.h>
#include <time.h>

#define WIDTH 800
#define HEIGHT 600
#define MAX_ITERATIONS 1000
#define COLOR_COUNT 256
#define ZOOM 1.05
#define OFFSET_X -400
#define OFFSET_Y -300

int main() {
    srand(time(NULL));
    int img[WIDTH][HEIGHT];
    int color[COLOR_COUNT];
    int i, j, k, l, iterations, x, y, zoom, colorIndex;
    double real, imag, c_re, c_im;

    for (i = 0; i < COLOR_COUNT; i++) {
        color[i] = rand() % 256;
    }

    for (i = 0; i < WIDTH; i++) {
        for (j = 0; j < HEIGHT; j++) {
            iterations = rand() % MAX_ITERATIONS;
            zoom = ZOOM;
            x = OFFSET_X + i * zoom;
            y = OFFSET_Y + j * zoom;

            for (k = 0; k < iterations; k++) {
                real = x;
                imag = y;

                for (l = 0; l < iterations; l++) {
                    c_re = real * real - imag * imag + x;
                    c_im = 2 * real * imag + y;
                    real = c_re;
                    imag = c_im;
                }

                if (real * real + imag * imag > 4) {
                    img[i][j] = color[k % COLOR_COUNT];
                    break;
                }
            }
        }
    }

    for (i = 0; i < WIDTH; i++) {
        for (j = 0; j < HEIGHT; j++) {
            printf("%d ", img[i][j]);
        }
        printf("\n");
    }

    return 0;
}