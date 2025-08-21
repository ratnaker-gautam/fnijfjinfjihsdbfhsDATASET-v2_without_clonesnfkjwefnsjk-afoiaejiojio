//Falcon2-11B DATASET v1.0 Category: Fractal Generation ; Style: sophisticated
#include <stdio.h>
#include <stdlib.h>
#include <math.h>

#define MAX_ITERATIONS 1000

// Calculate the magnitude of a complex number
double magnitude(double x, double y) {
    return sqrt(x*x + y*y);
}

// Check if a complex number is in the Mandelbrot set
int is_in_set(double cx, double cy, int max_iterations) {
    double x = 0;
    double y = 0;
    int iteration = 0;

    x = cx * 0.5 - 0.25;
    y = cy * 0.5 - 0.25;

    while (iteration < max_iterations && magnitude(x, y) < 2) {
        double next_x = x * x - y * y + cx;
        double next_y = 2 * x * y + cy;

        x = next_x;
        y = next_y;
        iteration++;
    }

    return iteration < max_iterations;
}

int main() {
    int width = 1024;
    int height = 768;

    double scale = 2.0 / (width - 1);

    FILE* output_file = fopen("mandelbrot.ppm", "w");
    if (output_file == NULL) {
        fprintf(stderr, "Error opening output file\n");
        return 1;
    }

    fprintf(output_file, "P6\n%d %d\n255\n", width, height);

    double x = 0.0;
    double y = 0.0;
    double cx = 0.0;
    double cy = 0.0;

    int width_pixel = width * scale;
    int height_pixel = height * scale;

    for (int y_pixel = 0; y_pixel < height_pixel; y_pixel++) {
        for (int x_pixel = 0; x_pixel < width_pixel; x_pixel++) {
            cx = x_pixel * scale - 0.5;
            cy = y_pixel * scale - 0.5;

            int iteration = 0;

            while (iteration < MAX_ITERATIONS && is_in_set(cx, cy, MAX_ITERATIONS)) {
                iteration++;
            }

            if (iteration < MAX_ITERATIONS) {
                fprintf(output_file, "%c", 255);
            } else {
                fprintf(output_file, "%c", 0);
            }
        }
    }

    fclose(output_file);

    return 0;
}