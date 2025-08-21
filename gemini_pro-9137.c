//GEMINI-pro DATASET v1.0 Category: Fractal Generation ; Style: random
#include <stdio.h>
#include <stdlib.h>
#include <complex.h>

#define WIDTH 800
#define HEIGHT 600

int main() {
    FILE *fp = fopen("fractal.ppm", "wb");
    fprintf(fp, "P3\n%d %d\n255\n", WIDTH, HEIGHT);

    double xmin = -2.0;
    double xmax = 1.0;
    double ymin = -1.5;
    double ymax = 1.5;

    double dx = (xmax - xmin) / WIDTH;
    double dy = (ymax - ymin) / HEIGHT;

    int iterations = 100;

    for (int y = 0; y < HEIGHT; y++) {
        for (int x = 0; x < WIDTH; x++) {
            double c_real = xmin + x * dx;
            double c_imag = ymin + y * dy;

            double z_real = 0.0;
            double z_imag = 0.0;

            int i;
            for (i = 0; i < iterations; i++) {
                double z_real_old = z_real;
                double z_imag_old = z_imag;

                z_real = z_real_old * z_real_old - z_imag_old * z_imag_old + c_real;
                z_imag = 2 * z_real_old * z_imag_old + c_imag;

                if (z_real * z_real + z_imag * z_imag > 4.0) {
                    break;
                }
            }

            double color = 255.0 * i / iterations;

            fprintf(fp, "%d %d %d ", (int)color, (int)color, (int)color);
        }
    }

    fclose(fp);

    return 0;
}