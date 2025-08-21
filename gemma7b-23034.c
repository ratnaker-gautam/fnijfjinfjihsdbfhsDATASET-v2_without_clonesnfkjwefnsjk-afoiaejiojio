//Gemma-7B DATASET v1.0 Category: Fractal Generation ; Style: cheerful
#include <stdio.h>
#include <stdlib.h>
#include <complex.h>

#define MAX_ITERATIONS 255

// Forward declaration of the complex number structure
typedef struct Complex {
    double real;
    double imag;
} Complex;

// Function to generate a complex number
Complex generate_complex(double real, double imag) {
    Complex number;
    number.real = real;
    number.imag = imag;
    return number;
}

// Function to calculate the square of a complex number
Complex square(Complex number) {
    Complex result;
    result.real = number.real * number.real - number.imag * number.imag;
    result.imag = 2 * number.real * number.imag;
    return result;
}

// Function to check if a complex number is in the Julia set
int julia_set(Complex number) {
    int iterations = 0;
    while (iterations < MAX_ITERATIONS && abs(number.real) < 2 && abs(number.imag) < 2) {
        number = square(number);
        number.real += 1.0;
        iterations++;
    }
    return iterations;
}

int main() {
    int x, y;
    Complex number;

    // Get the pixel dimensions
    printf("Enter the number of pixels: ");
    scanf("%d", &x);
    printf("Enter the number of pixels: ");
    scanf("%d", &y);

    // Allocate memory for the image
    unsigned int *image = (unsigned int *)malloc(x * y * sizeof(unsigned int));

    // Generate the fractal
    for (int i = 0; i < x; i++) {
        for (int j = 0; j < y; j++) {
            number = generate_complex(i / (double)x, j / (double)y);
            image[i * y + j] = julia_set(number) * 255;
        }
    }

    // Display the fractal
    printf("Fractal generated!\n");
    free(image);
    return 0;
}