//Falcon-180B DATASET v1.0 Category: Fractal Generation ; Style: thoughtful
#include <stdio.h>
#include <stdlib.h>
#include <math.h>

#define WIDTH 800
#define HEIGHT 600
#define MAX_ITERATIONS 100

void fractal(int x, int y, int iterations) {
    if (iterations == 0) {
        printf("*");
        return;
    }

    double c_real = -0.70176;
    double c_imag = 0.3842;
    double z_real = 0;
    double z_imag = 0;

    for (int i = 0; i < iterations; i++) {
        double temp_real = z_real * z_real - z_imag * z_imag + c_real;
        double temp_imag = 2 * z_real * z_imag + c_imag;
        z_real = temp_real;
        z_imag = temp_imag;

        if (z_real * z_real + z_imag * z_imag > 4) {
            printf("*");
            return;
        }
    }
}

int main() {
    FILE *file = fopen("fractal.png", "wb");
    if (!file) {
        printf("Error creating file\n");
        exit(1);
    }

    fprintf(file, "<?xml version=\"1.0\" standalone=\"no\"?>\n");
    fprintf(file, "<!DOCTYPE svg PUBLIC \"-//W3C//DTD SVG 1.1//EN\"\n");
    fprintf(file, "\"http://www.w3.org/Graphics/SVG/1.1/DTD/svg11.dtd\">\n");
    fprintf(file, "<svg width=\"%d\" height=\"%d\" version=\"1.1\" xmlns=\"http://www.w3.org/2000/svg\">\n", WIDTH, HEIGHT);

    for (int y = 0; y < HEIGHT; y++) {
        for (int x = 0; x < WIDTH; x++) {
            fractal(x, y, MAX_ITERATIONS);
        }
    }

    fprintf(file, "</svg>");
    fclose(file);

    return 0;
}