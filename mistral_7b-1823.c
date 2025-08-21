//MISTRAL-7B DATASET v1.0 Category: Math exercise ; Style: portable
#include <stdio.h>
#include <stdlib.h>
#include <complex.h>
#include <math.h>
#include <string.h>
#include <ctype.h>

#define MAX_ITERATIONS 1000
#define WIDTH 81
#define HEIGHT 21

typedef complex double cplx;

void mandelbrot_tree(int x, int y, int depth, char *buffer) {
    cplx z = 0;
    cplx c;
    int i;

    c = (depth > 0) ? (cplx){1.5 * I * pow(0.6, depth), 0} : 0;
    for (i = 0; i < MAX_ITERATIONS; i++) {
        z = z * z + c + (cplx){x / WIDTH * 2.0, y / HEIGHT * 2.0};
        if (cabs(z) > 2.0) {
            buffer[x + y * WIDTH] = (depth > 0) ? '^' : ' ';
            break;
        }
    }

    if (depth > 0) {
        mandelbrot_tree(x - 1, y, depth + 1, buffer);
        mandelbrot_tree(x + 1, y, depth + 1, buffer);
        mandelbrot_tree(x - 1, y + 1, depth + 1, buffer);
        mandelbrot_tree(x + 1, y + 1, depth + 1, buffer);
    }
}

int main(void) {
    char buffer[WIDTH * HEIGHT];

    memset(buffer, ' ', sizeof(buffer));
    mandelbrot_tree(WIDTH / 2, HEIGHT / 2, 0, buffer);

    for (int y = 0; y < HEIGHT; y++) {
        for (int x = 0; x < WIDTH; x++) {
            putchar(isalpha(buffer[x + y * WIDTH]) ? buffer[x + y * WIDTH] : x >= WIDTH / 2 && y >= HEIGHT / 2 ? buffer[x + y * WIDTH] : ' ');
        }
        putchar('\n');
    }

    return EXIT_SUCCESS;
}