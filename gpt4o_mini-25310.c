//GPT-4o-mini DATASET v1.0 Category: Fractal Generation ; Style: detailed
#include <stdio.h>
#include <stdlib.h>

#define WIDTH 800
#define HEIGHT 800
#define MAX_ITER 1000

typedef struct {
    unsigned char r, g, b;
} Color;

// Function to map pixel position to complex number
void getComplex(int x, int y, double *real, double *imag) {
    *real = (x - WIDTH / 2.0) * 4.0 / WIDTH;
    *imag = (y - HEIGHT / 2.0) * 4.0 / HEIGHT;
}

// Function to calculate the Mandelbrot set
int mandelbrot(double real, double imag) {
    double r = 0.0, i = 0.0;
    int iter;
    for (iter = 0; iter < MAX_ITER; iter++) {
        double r2 = r * r, i2 = i * i;
        if (r2 + i2 > 4.0) break; // Escape condition
        i = 2.0 * r * i + imag;
        r = r2 - i2 + real;
    }
    return iter;
}

// Function to convert iteration count to color
Color getColor(int iterations) {
    Color color;
    if (iterations == MAX_ITER) {
        color.r = color.g = color.b = 0; // inside
    } else {
        // Use a gradient based on iterations
        color.r = (iterations % 256);
        color.g = (iterations * 5 % 256);
        color.b = (iterations * 10 % 256);
    }
    return color;
}

// Main function to create the Mandelbrot image
int main() {
    FILE *file = fopen("mandelbrot.ppm", "w");
    if (!file) {
        fprintf(stderr, "Could not create image file.\n");
        return 1;
    }
    
    // Write the PPM header
    fprintf(file, "P3\n%d %d\n255\n", WIDTH, HEIGHT);
    
    // Loop through each pixel
    for (int y = 0; y < HEIGHT; y++) {
        for (int x = 0; x < WIDTH; x++) {
            double real, imag;
            getComplex(x, y, &real, &imag);
            int iterations = mandelbrot(real, imag);
            Color color = getColor(iterations);
            
            // Write color to the PPM file
            fprintf(file, "%d %d %d ", color.r, color.g, color.b);
        }
        fprintf(file, "\n"); // New line for each row of pixels
    }

    fclose(file);
    printf("Mandelbrot set generated as 'mandelbrot.ppm'.\n");
    return 0;
}