//GPT-4o-mini DATASET v1.0 Category: Fractal Generation ; Style: introspective
#include <stdio.h>
#include <stdlib.h>
#include <math.h>
#include <unistd.h>
#include <string.h>

#define WIDTH 800
#define HEIGHT 800
#define ITERATIONS 1000

typedef struct {
    int r, g, b;
} Color;

Color getColor(int iteration) {
    if (iteration == ITERATIONS) {
        return (Color){0, 0, 0}; // black for points that did not escape
    }
    return (Color){iteration % 256, (iteration * 5) % 256, (iteration * 10) % 256}; // a colorful spectrum
}

int mandelbrot(double real, double imag) {
    double c_real = real;
    double c_imag = imag;
    int iteration;

    for (iteration = 0; iteration < ITERATIONS; iteration++) {
        double new_real = c_real * c_real - c_imag * c_imag + real;
        double new_imag = 2 * c_real * c_imag + imag;

        if ((new_real * new_real + new_imag * new_imag) > 4.0) {
            break;
        }

        c_real = new_real;
        c_imag = new_imag;
    }

    return iteration;
}

void generateMandelbrot(const char *filename) {
    FILE *fp = fopen(filename, "w");
    if (!fp) {
        perror("Failed to open file");
        exit(EXIT_FAILURE);
    }

    fprintf(fp, "P3\n%d %d\n255\n", WIDTH, HEIGHT); // PPM header

    for (int y = 0; y < HEIGHT; y++) {
        for (int x = 0; x < WIDTH; x++) {
            double real = (x - WIDTH / 2.0) * 4.0 / WIDTH; // Scale to real part
            double imag = (y - HEIGHT / 2.0) * 4.0 / HEIGHT; // Scale to imaginary part
            int iterations = mandelbrot(real, imag);
            Color color = getColor(iterations);
            fprintf(fp, "%d %d %d\n", color.r, color.g, color.b);
        }
    }

    fclose(fp);
    printf("Mandelbrot fractal generated as '%s'.\n", filename);
}

void createPNG(const char *ppm_filename, const char *png_filename) {
    char command[256];
    snprintf(command, sizeof(command), "convert %s %s", ppm_filename, png_filename);
    system(command);
}

int main(int argc, char *argv[]) {
    char *filename = "mandelbrot.ppm";
    char *png_filename = "mandelbrot.png";

    if (argc > 1) {
        filename = argv[1];
        if (argc > 2) {
            png_filename = argv[2];
        }
    }

    printf("Generating Mandelbrot fractal...\n");
    generateMandelbrot(filename);
    createPNG(filename, png_filename);
    printf("Generated PNG image '%s'.\n", png_filename);

    return 0;
}