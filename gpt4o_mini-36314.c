//GPT-4o-mini DATASET v1.0 Category: Fractal Generation ; Style: happy
#include <stdio.h>
#include <stdlib.h>

#define WIDTH 800
#define HEIGHT 800
#define MAX_ITER 1000

// Function to map a number from a given range to a different range
double map(double value, double start1, double stop1, double start2, double stop2) {
    return start2 + (stop2 - start2) * (value - start1) / (stop1 - start1);
}

// Escape Time Algorithm for Mandelbrot set
int mandelbrot(double real, double imag) {
    int iter = 0;
    double z_real = 0.0;
    double z_imag = 0.0;
    while (iter < MAX_ITER && (z_real * z_real + z_imag * z_imag) <= 4.0) {
        double temp_real = z_real * z_real - z_imag * z_imag + real;
        z_imag = 2.0 * z_real * z_imag + imag;
        z_real = temp_real;
        iter++;
    }
    return iter;
}

// Function to create the PPM file and generate the fractal
void generate_mandelbrot() {
    FILE *file = fopen("mandelbrot.ppm", "w");
    if (!file) {
        perror("Unable to create image file");
        exit(EXIT_FAILURE);
    }

    fprintf(file, "P3\n%d %d\n255\n", WIDTH, HEIGHT);

    for (int y = 0; y < HEIGHT; y++) {
        for (int x = 0; x < WIDTH; x++) {
            double real = map(x, 0, WIDTH, -2.5, 1.0);
            double imag = map(y, 0, HEIGHT, -1.0, 1.0);
            int iter = mandelbrot(real, imag);

            int r = (iter % 256);
            int g = (iter * 2 % 256);
            int b = (iter * 3 % 256);

            if (iter == MAX_ITER) {
                r = g = b = 0; // Set the color to black for points in the set
            }

            fprintf(file, "%d %d %d ", r, g, b);
        }
    }

    fclose(file);
    printf("Yay! Mandelbrot fractal image created successfully as 'mandelbrot.ppm'. Enjoy the beauty!\n");
}

int main() {
    printf("Let's create a colorful Mandelbrot fractal art!\n");
    generate_mandelbrot();
    return 0;
}