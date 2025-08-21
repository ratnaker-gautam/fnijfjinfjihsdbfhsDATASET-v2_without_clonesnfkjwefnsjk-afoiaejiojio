//LLAMA2-13B DATASET v1.0 Category: Math exercise ; Style: careful
#include <stdio.h>
#include <math.h>

// Define a complex number structure
typedef struct {
    double real;
    double imag;
} complex;

// Define a function to add two complex numbers
complex add_complex(complex a, complex b) {
    return (complex) {
        a.real + b.real,
        a.imag + b.imag
    };
}

// Define a function to multiply two complex numbers
complex multiply_complex(complex a, complex b) {
    return (complex) {
        a.real * b.real - a.imag * b.imag,
        a.real * b.imag + a.imag * b.real
    };
}

// Define a function to calculate the magnitude of a complex number
double magnitude(complex a) {
    return sqrt(a.real * a.real + a.imag * a.imag);
}

// Define a function to calculate the argument of a complex number
double argument(complex a) {
    return atan2(a.imag, a.real);
}

int main() {
    // Declare and initialize complex numbers
    complex a = {3, 4}, b = {2, 1}, c = {1, 0};

    // Calculate the sum of a and b
    complex sum = add_complex(a, b);
    printf("The sum of a and b is: %f + %fi\n", sum.real, sum.imag);

    // Calculate the product of a and b
    complex product = multiply_complex(a, b);
    printf("The product of a and b is: %f + %fi\n", product.real, product.imag);

    // Calculate the magnitude of c
    double magnitude_c = magnitude(c);
    printf("The magnitude of c is: %f\n", magnitude_c);

    // Calculate the argument of c
    double argument_c = argument(c);
    printf("The argument of c is: %f\n", argument_c);

    return 0;
}