//GEMINI-pro DATASET v1.0 Category: Digital signal processing ; Style: interoperable
#include <stdio.h>
#include <stdlib.h>
#include <math.h>

// Complex number struct
typedef struct {
    double real;
    double imag;
} complex_t;

// Function to add two complex numbers
complex_t complex_add(complex_t a, complex_t b) {
    complex_t c;
    c.real = a.real + b.real;
    c.imag = a.imag + b.imag;
    return c;
}

// Function to subtract two complex numbers
complex_t complex_subtract(complex_t a, complex_t b) {
    complex_t c;
    c.real = a.real - b.real;
    c.imag = a.imag - b.imag;
    return c;
}

// Function to multiply two complex numbers
complex_t complex_multiply(complex_t a, complex_t b) {
    complex_t c;
    c.real = a.real * b.real - a.imag * b.imag;
    c.imag = a.real * b.imag + a.imag * b.real;
    return c;
}

// Function to divide two complex numbers
complex_t complex_divide(complex_t a, complex_t b) {
    complex_t c;
    double denom = b.real * b.real + b.imag * b.imag;
    c.real = (a.real * b.real + a.imag * b.imag) / denom;
    c.imag = (a.imag * b.real - a.real * b.imag) / denom;
    return c;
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

int main() {
    // Create two complex numbers
    complex_t a = {1.0, 2.0};
    complex_t b = {3.0, 4.0};

    // Print the original complex numbers
    printf("a = ");
    complex_print(a);
    printf("b = ");
    complex_print(b);

    // Add the two complex numbers
    complex_t c = complex_add(a, b);

    // Print the result of the addition
    printf("a + b = ");
    complex_print(c);

    // Subtract the two complex numbers
    c = complex_subtract(a, b);

    // Print the result of the subtraction
    printf("a - b = ");
    complex_print(c);

    // Multiply the two complex numbers
    c = complex_multiply(a, b);

    // Print the result of the multiplication
    printf("a * b = ");
    complex_print(c);

    // Divide the two complex numbers
    c = complex_divide(a, b);

    // Print the result of the division
    printf("a / b = ");
    complex_print(c);

    // Calculate the magnitude of the complex number a
    double magnitude = complex_magnitude(a);

    // Print the magnitude of the complex number a
    printf("Magnitude of a = %f\n", magnitude);

    // Calculate the phase of the complex number a
    double phase = complex_phase(a);

    // Print the phase of the complex number a
    printf("Phase of a = %f\n", phase);

    return 0;
}