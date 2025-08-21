//Falcon-180B DATASET v1.0 Category: Fractal Generation ; Style: realistic
#include <stdio.h>
#include <stdlib.h>
#include <math.h>

#define WIDTH 800
#define HEIGHT 800
#define MAX_ITERATIONS 1000
#define ZOOM 1.5

int mandelbrot(int x, int y, int max_iterations) {
    double real = (double)x / WIDTH * 3.5 - 2.5;
    double imag = (double)y / HEIGHT * 2.0 - 1.0;
    double zreal = 0, zimag = 0;
    int iterations = 0;

    while (iterations < max_iterations && zreal * zreal + zimag * zimag < 4.0) {
        double newreal = zreal * zreal - zimag * zimag + real;
        double newimag = 2.0 * zreal * zimag + imag;
        zreal = newreal;
        zimag = newimag;
        iterations++;
    }

    return iterations;
}

void generate_fractal(int x, int y, int width, int height, int max_iterations) {
    for (int i = 0; i < height; i++) {
        for (int j = 0; j < width; j++) {
            int iterations = mandelbrot(x + j, y + i, max_iterations);
            if (iterations == max_iterations) {
                printf("*");
            } else {
                int color = (iterations * 32) / max_iterations;
                printf("%c", "abcdefghijklmnopqrstuvwxyzABCDEFGHIJKLMNOPQRSTUVWXYZ"[color % 26]);
            }
        }
        printf("\n");
    }
}

int main() {
    int x = -2.0, y = -1.5;
    int width = WIDTH, height = HEIGHT;
    int max_iterations = MAX_ITERATIONS;

    while (1) {
        system("clear");
        generate_fractal(x, y, width, height, max_iterations);
        printf("Press any key to zoom in, q to quit.\n");
        char c = getchar();
        if (c == 'q' || c == 27) {
            break;
        } else if (c!= '\n') {
            x += (double)WIDTH / 80.0;
            y += (double)HEIGHT / 80.0;
            width *= ZOOM;
            height *= ZOOM;
            max_iterations *= 2;
        }
    }

    return 0;
}