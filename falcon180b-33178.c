//Falcon-180B DATASET v1.0 Category: Fractal Generation ; Style: romantic
#include <stdio.h>
#include <stdlib.h>
#include <math.h>

#define WIDTH 800
#define HEIGHT 600
#define MAX_ITERATIONS 1000
#define ZOOM 1.1
#define OFFSET_X -400
#define OFFSET_Y -300

void draw_fractal(int x1, int y1, int x2, int y2) {
    int i, j, iterations;
    double real, imag, temp_real, temp_imag;

    real = x1;
    imag = y1;

    for (iterations = 0; iterations < MAX_ITERATIONS; iterations++) {
        temp_real = real * real - imag * imag + OFFSET_X;
        temp_imag = 2 * real * imag + OFFSET_Y;
        real = temp_real;
        imag = temp_imag;

        if (real * real + imag * imag > 4) {
            break;
        }
    }

    if (iterations == MAX_ITERATIONS) {
        printf("(%d, %d)\n", x1, y1);
    } else {
        for (i = 0; i < iterations; i++) {
            for (j = 0; j < iterations - i - 1; j++) {
                printf(" ");
            }
            printf("*");
        }
        printf("\n");
    }
}

void generate_fractal(int x1, int y1, int x2, int y2, double zoom) {
    int i, j;
    double offset_x, offset_y;

    for (i = x1; i <= x2; i++) {
        offset_x = (i - WIDTH / 2) / (WIDTH / 2) * zoom + OFFSET_X;
        for (j = y1; j <= y2; j++) {
            offset_y = (j - HEIGHT / 2) / (HEIGHT / 2) * zoom + OFFSET_Y;
            draw_fractal(i, j, i + 1, j + 1);
        }
    }
}

int main() {
    generate_fractal(0, 0, WIDTH - 1, HEIGHT - 1, ZOOM);

    return 0;
}