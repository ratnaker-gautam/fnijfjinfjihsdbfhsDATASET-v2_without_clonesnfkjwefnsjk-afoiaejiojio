//MISTRAL-7B DATASET v1.0 Category: Math exercise ; Style: all-encompassing
#include <stdio.h>
#include <stdlib.h>
#include <complex.h>
#include <math.h>
#include <string.h>
#include <unistd.h>

#define WIDTH 1024
#define HEIGHT 1024
#define MAX_ITERATIONS 1000
#define MIN_X -2.0
#define MAX_X 1.0
#define MIN_Y -1.5
#define MAX_Y 1.5
#define SCALE 5.0

typedef struct Complex {
    double real;
    double imag;
} Complex;

Complex z, c, temp;
int iterations;

void mandelbrot_set(Complex c) {
    z.real = 0;
    z.imag = 0;
    iterations = 0;

    while (abs(z.real * z.real + z.imag * z.imag) <= 4 && iterations < MAX_ITERATIONS) {
        temp = z;
        z.real = pow(z.real * z.real - z.imag * z.imag, 0.5) * (1.0 + I * c.imag) + z.real;
        z.imag = 2 * z.imag * z.real + c.real;
    }

    printf("%lf,%lf -> Iterations: %d\n", creal(c.real), cimag(c.real), iterations);
}

int main() {
    int x, y;
    double dx, dy;

    Complex *buffer;
    buffer = (Complex *)calloc(WIDTH * HEIGHT, sizeof(Complex));

    for (y = 0; y < HEIGHT; y++) {
        dy = (MAX_Y - MIN_Y) / HEIGHT;
        for (x = 0; x < WIDTH; x++) {
            dx = (MAX_X - MIN_X) / WIDTH;
            c.real = MIN_X + x * dx;
            c.imag = MIN_Y + y * dy;
            mandelbrot_set(c);
            buffer[y * WIDTH + x] = c;
        }
    }

    freopen("output.txt", "w", stdout);
    for (y = 0; y < HEIGHT; y++) {
        for (x = 0; x < WIDTH; x++) {
            fprintf(stdout, "%d ", iterations = (int)ceil(log10(1 + (double)iterations)) - 1);
            if (iterations == 0 || x == WIDTH - 1) {
                fprintf(stdout, "\n");
            }
        }
        if (y == HEIGHT - 1) {
            printf("\n");
        }
        sleep(0.0001);
        system("clear");
        printf("\033[1;%dH", 2 + 2 * y / 25);
        printf("|");
        for (x = 0; x < WIDTH; x++) {
            printf("%c", 219 + (iterations > 10 && iterations < 128) ? 128 : 160);
            if (x == WIDTH - 1) {
                printf("|\n");
            }
        }
    }

    free(buffer);
    return 0;
}