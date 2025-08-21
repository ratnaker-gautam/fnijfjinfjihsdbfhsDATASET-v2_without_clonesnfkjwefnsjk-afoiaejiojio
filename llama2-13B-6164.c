//LLAMA2-13B DATASET v1.0 Category: Math exercise ; Style: mathematical
#include <stdio.h>
#include <stdlib.h>
#include <math.h>

// Define a complex number structure
typedef struct {
    double real;
    double imag;
} complex;

// Define a function to calculate the magnitude of a complex number
double magnitude(complex z) {
    return sqrt(z.real * z.real + z.imag * z.imag);
}

// Define a function to calculate the argument of a complex number
double argument(complex z) {
    return atan2(z.imag, z.real);
}

// Define a function to calculate the conjugate of a complex number
complex conjugate(complex z) {
    return (complex) { z.real, -z.imag };
}

// Define a function to calculate the product of two complex numbers
complex product(complex a, complex b) {
    return (complex) { a.real * b.real - a.imag * b.imag,
                        a.real * b.imag + a.imag * b.real };
}

// Define a function to calculate the quotient of two complex numbers
complex quotient(complex a, complex b) {
    return (complex) { (a.real * b.real + a.imag * b.imag) / (b.real * b.real + b.imag * b.imag),
                        (a.real * b.imag - a.imag * b.real) / (b.real * b.imag + b.imag * b.real) };
}

int main() {
    // Declare and initialize complex variables
    complex a = { 2, 3 };
    complex b = { 4, 5 };
    complex c;

    // Calculate the magnitude and argument of a
    printf("Magnitude of a = %f\n", magnitude(a));
    printf("Argument of a = %f\n", argument(a));

    // Calculate the conjugate of a
    c = conjugate(a);
    printf("Conjugate of a = %f + %fi\n", c.real, c.imag);

    // Calculate the product of a and b
    c = product(a, b);
    printf("Product of a and b = %f + %fi\n", c.real, c.imag);

    // Calculate the quotient of a and b
    c = quotient(a, b);
    printf("Quotient of a and b = %f + %fi\n", c.real, c.imag);

    return 0;
}