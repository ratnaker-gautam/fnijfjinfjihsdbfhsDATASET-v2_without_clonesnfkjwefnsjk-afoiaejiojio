//Falcon-180B DATASET v1.0 Category: Fractal Generation ; Style: Ada Lovelace
#include <stdio.h>
#include <stdlib.h>
#include <math.h>

// Define the maximum number of iterations
#define MAX_ITERATIONS 100

// Define the complex number structure
typedef struct {
    double real;
    double imag;
} Complex;

// Define the function to calculate the Mandelbrot set
int mandelbrot(double x, double y, int iterations) {
    Complex z = {0, 0};
    Complex c = {x, y};

    // Iterate the Mandelbrot set
    for (int i = 0; i < iterations; i++) {
        Complex temp = {0, 0};
        temp.real = pow(z.real, 2) - pow(z.imag, 2) + c.real;
        temp.imag = 2 * z.real * z.imag + c.imag;
        z = temp;
        if (pow(z.real, 2) + pow(z.imag, 2) > 4) {
            return i;
        }
    }

    // Return the maximum number of iterations
    return MAX_ITERATIONS;
}

// Define the function to print the Mandelbrot set
void print_mandelbrot(int width, int height, double x_min, double x_max, double y_min, double y_max) {
    double dx = (x_max - x_min) / width;
    double dy = (y_max - y_min) / height;

    for (int x = 0; x < width; x++) {
        for (int y = 0; y < height; y++) {
            double real = x_min + x * dx;
            double imag = y_min + y * dy;
            int iterations = mandelbrot(real, imag, MAX_ITERATIONS);
            printf("%d ", iterations);
        }
        printf("\n");
    }
}

// Define the main function
int main() {
    int width, height;
    double x_min, x_max, y_min, y_max;

    // Get the user input
    printf("Enter the width of the image: ");
    scanf("%d", &width);
    printf("Enter the height of the image: ");
    scanf("%d", &height);
    printf("Enter the x-axis minimum value: ");
    scanf("%lf", &x_min);
    printf("Enter the x-axis maximum value: ");
    scanf("%lf", &x_max);
    printf("Enter the y-axis minimum value: ");
    scanf("%lf", &y_min);
    printf("Enter the y-axis maximum value: ");
    scanf("%lf", &y_max);

    // Print the Mandelbrot set
    print_mandelbrot(width, height, x_min, x_max, y_min, y_max);

    return 0;
}