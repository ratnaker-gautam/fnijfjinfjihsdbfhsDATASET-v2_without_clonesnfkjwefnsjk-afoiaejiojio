//Falcon-180B DATASET v1.0 Category: Pixel Art Generator ; Style: ultraprecise
#include <stdio.h>
#include <stdlib.h>
#include <math.h>
#include <time.h>

#define WIDTH 800
#define HEIGHT 600
#define MAX_ITERATIONS 500

int main() {
    srand(time(NULL));
    int pixel_size = 2;
    int x, y, r, g, b;
    FILE *output = fopen("pixel_art.png", "wb");

    fprintf(output, "P6\n%d %d\n255\n", WIDTH, HEIGHT);

    for (y = 0; y < HEIGHT; y++) {
        for (x = 0; x < WIDTH; x++) {
            r = g = b = 0;
            int iterations = 0;

            while (iterations < MAX_ITERATIONS && (r + g + b < 10)) {
                double x1 = (double)x / WIDTH * 4.0 - 2.0;
                double y1 = (double)y / HEIGHT * 4.0 - 2.0;

                double real = x1;
                double imaginary = y1;

                for (int i = 0; i < pixel_size; i++) {
                    double temp_real = real * real - imaginary * imaginary + x1;
                    imaginary = 2.0 * real * imaginary + y1;
                    real = temp_real;
                }

                if (real * real + imaginary * imaginary <= 4.0) {
                    r += 1;
                } else {
                    r = 0;
                }

                iterations++;
            }

            r = r * 255 / MAX_ITERATIONS;
            g = r;
            b = r;

            fprintf(output, "%d %d %d\n", r, g, b);
        }
    }

    fclose(output);
    return 0;
}