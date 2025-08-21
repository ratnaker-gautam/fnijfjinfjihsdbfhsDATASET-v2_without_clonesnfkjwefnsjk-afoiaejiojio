//MISTRAL-7B DATASET v1.0 Category: Fractal Generation ; Style: energetic
#include <stdio.h>
#include <stdlib.h>
#include <complex.h>
#include <string.h>
#include <math.h>
#include <time.h>

#define WIDTH 800
#define HEIGHT 800
#define MAX_ITERATIONS 1000
#define ZOOM 1.2
#define MOVE_X -0.2
#define MOVE_Y 0.2
#define RED_SHIFT 16
#define GREEN_SHIFT 8
#define BLUE_SHIFT 0

typedef complex double complex_number;

void mandelbrot(int x, int y, int *pIterations) {
    complex_number z = 0, c = I * (MOVE_X + (x * ZOOM)) + MOVE_Y + (I * (WIDTH / 2.0) / ZOOM) + (complex)(0, (HEIGHT / 2.0) / ZOOM);
    int i;

    for (i = 0; i < MAX_ITERATIONS; i++) {
        z = z * z + c;
        if (cabs(z) > 2.0) {
            *pIterations = i;
            break;
        }
    }
}

void generate_image(int x, int y) {
    int iterations;
    complex_number z;
    unsigned char r, g, b;

    mandelbrot(x, y, &iterations);

    r = iterations % 256;
    g = (iterations >> 8) % 256;
    b = (iterations >> 16) % 256;

    printf("\033[%d;%dH", y + 400, x);
    printf("\033[%dm%dm%dm", (int)(r << RED_SHIFT | g << GREEN_SHIFT | b << BLUE_SHIFT), r, g, b);
    printf(" %3d", iterations);
}

int main() {
    int x, y, i;
    clock_t start, end;

    start = clock();

    for (y = 0; y < HEIGHT; y++) {
        for (x = 0; x < WIDTH; x++) {
            generate_image(x, y);
        }
        printf("\n");
    }

    end = clock();
    printf("\nExecution time: %.6f seconds\n", (end - start) / CLOCKS_PER_SEC);

    return 0;
}