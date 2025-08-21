//GEMINI-pro DATASET v1.0 Category: Digital signal processing ; Style: accurate
#include <stdio.h>
#include <stdlib.h>
#include <math.h>
#include <complex.h>

// Define the complex data type
typedef struct {
    double real;
    double imag;
} complex_t;

// Function to perform complex multiplication
complex_t complex_multiply(complex_t a, complex_t b) {
    complex_t result;
    result.real = a.real * b.real - a.imag * b.imag;
    result.imag = a.real * b.imag + a.imag * b.real;
    return result;
}

// Function to perform complex addition
complex_t complex_add(complex_t a, complex_t b) {
    complex_t result;
    result.real = a.real + b.real;
    result.imag = a.imag + b.imag;
    return result;
}

// Function to perform complex subtraction
complex_t complex_subtract(complex_t a, complex_t b) {
    complex_t result;
    result.real = a.real - b.real;
    result.imag = a.imag - b.imag;
    return result;
}

// Function to perform complex division
complex_t complex_divide(complex_t a, complex_t b) {
    complex_t result;
    double denominator = b.real * b.real + b.imag * b.imag;
    result.real = (a.real * b.real + a.imag * b.imag) / denominator;
    result.imag = (a.imag * b.real - a.real * b.imag) / denominator;
    return result;
}

// Function to calculate the magnitude of a complex number
double complex_magnitude(complex_t a) {
    return sqrt(a.real * a.real + a.imag * a.imag);
}

// Function to calculate the phase of a complex number
double complex_phase(complex_t a) {
    return atan2(a.imag, a.real);
}

// Function to print a complex number
void complex_print(complex_t a) {
    printf("(%f, %f)\n", a.real, a.imag);
}

// Main function
int main() {
    // Define two complex numbers
    complex_t a = {1.0, 2.0};
    complex_t b = {3.0, 4.0};

    // Perform complex multiplication
    complex_t c = complex_multiply(a, b);
    printf("Complex multiplication: ");
    complex_print(c);

    // Perform complex addition
    c = complex_add(a, b);
    printf("Complex addition: ");
    complex_print(c);

    // Perform complex subtraction
    c = complex_subtract(a, b);
    printf("Complex subtraction: ");
    complex_print(c);

    // Perform complex division
    c = complex_divide(a, b);
    printf("Complex division: ");
    complex_print(c);

    // Calculate the magnitude of a complex number
    double magnitude = complex_magnitude(a);
    printf("Magnitude: %f\n", magnitude);

    // Calculate the phase of a complex number
    double phase = complex_phase(a);
    printf("Phase: %f\n", phase);

    return 0;
}