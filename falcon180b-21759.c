//Falcon-180B DATASET v1.0 Category: Fractal Generation ; Style: irregular
#include <stdio.h>
#include <stdlib.h>
#include <math.h>
#include <time.h>

#define WIDTH 800
#define HEIGHT 600
#define MAX_ITERATIONS 1000

int main() {
    srand(time(NULL));

    int x, y;
    double real, imag;
    double center_x = WIDTH / 2.0;
    double center_y = HEIGHT / 2.0;
    double zoom = 1.0;

    for (y = 0; y < HEIGHT; y++) {
        for (x = 0; x < WIDTH; x++) {
            real = (double)x / WIDTH * 3.0 - 2.0;
            imag = (double)y / HEIGHT * 2.0 + 1.0;

            int iterations = 0;

            while (iterations < MAX_ITERATIONS) {
                double new_real = real * real - imag * imag + center_x;
                double new_imag = 2.0 * real * imag + center_y;

                if (new_real * new_real + new_imag * new_imag > 4.0) {
                    break;
                }

                real = new_real;
                imag = new_imag;

                iterations++;
            }

            double color = (double)iterations / MAX_ITERATIONS * 255.0;

            if (iterations == MAX_ITERATIONS) {
                color = 0.0;
            }

            printf("SetPixel(%d, %d, %d)\n", x, y, (int)color);
        }
    }

    return 0;
}