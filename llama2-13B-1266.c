//LLAMA2-13B DATASET v1.0 Category: Math exercise ; Style: relaxed
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

// Define a struct for a complex number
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

// Define a function to generate a random complex number
complex random_complex() {
    return (complex) {
        drand48() * 10.0 + 5.0,
        drand48() * 10.0 + 5.0
    };
}

int main() {
    srand(time(NULL));

    // Generate a random complex number
    complex a = random_complex();

    // Add two complex numbers
    complex b = add_complex(a, random_complex());
    printf("a + random = %f + %fi\n", b.real, b.imag);

    // Multiply two complex numbers
    complex c = multiply_complex(a, b);
    printf("a * b = %f + %fi\n", c.real, c.imag);

    // Calculate the magnitude and argument of a complex number
    double mag = magnitude(a);
    double arg = argument(a);
    printf("magnitude of a = %f\n", mag);
    printf("argument of a = %f\n", arg);

    return 0;
}