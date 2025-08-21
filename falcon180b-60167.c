//Falcon-180B DATASET v1.0 Category: Fractal Generation ; Style: Ada Lovelace
#include <stdio.h>
#include <stdlib.h>
#include <math.h>

int main() {
    int x, y, octave, max_iterations;
    double zoom, rotation;

    printf("Enter the octave: ");
    scanf("%d", &octave);

    printf("Enter the maximum number of iterations: ");
    scanf("%d", &max_iterations);

    printf("Enter the zoom factor: ");
    scanf("%lf", &zoom);

    printf("Enter the rotation angle (in degrees): ");
    scanf("%lf", &rotation);

    for (y = 0; y < 600; y++) {
        for (x = 0; x < 800; x++) {
            double real = x / 10.0 - 3.5;
            double imag = y / 10.0 - 2.0;

            int iterations = 0;

            while (iterations < max_iterations && pow(real, 2.0) + pow(imag, 2.0) < 4.0) {
                double new_real = pow(real, 2.0) - imag + (real - 0.8);
                double new_imag = 2.0 * real * imag + 1.6;

                real = new_real;
                imag = new_imag;

                iterations++;
            }

            if (iterations == max_iterations) {
                printf(".");
            } else {
                double hue = iterations / (double)max_iterations;

                printf("%c", (int)(hue * 6.0) % 6 + '0');
            }
        }
        printf("\n");
    }

    return 0;
}