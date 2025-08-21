//Code Llama-13B DATASET v1.0 Category: Fractal Generation ; Style: Romeo and Juliet
/*
 * C Fractal Generation in a Romeo and Juliet Style
 */

#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <math.h>

#define WIDTH 800
#define HEIGHT 800
#define MAX_ITERATIONS 100
#define ESCAPE_RADIUS 2
#define MIN_COLOR 0
#define MAX_COLOR 255

typedef struct {
    double x, y;
} Complex;

Complex juliet(Complex z, Complex c) {
    return (Complex){z.x * z.x - z.y * z.y + c.x, 2 * z.x * z.y + c.y};
}

int main(void) {
    Complex z, c;
    int i, j, iteration;
    char color[10];

    for (i = 0; i < WIDTH; i++) {
        for (j = 0; j < HEIGHT; j++) {
            z.x = (double)i / WIDTH * 4 - 2;
            z.y = (double)j / HEIGHT * 4 - 2;
            c.x = (double)i / WIDTH * 4 - 2;
            c.y = (double)j / HEIGHT * 4 - 2;

            iteration = 0;
            while (z.x * z.x + z.y * z.y < ESCAPE_RADIUS && iteration < MAX_ITERATIONS) {
                z = juliet(z, c);
                iteration++;
            }

            if (iteration == MAX_ITERATIONS) {
                sprintf(color, "%d,%d,%d", MIN_COLOR, MIN_COLOR, MIN_COLOR);
            } else {
                sprintf(color, "%d,%d,%d", MAX_COLOR, MAX_COLOR, MAX_COLOR);
            }

            printf("%s ", color);
        }
        printf("\n");
    }

    return 0;
}