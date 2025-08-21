//LLAMA2-13B DATASET v1.0 Category: Educational ; Style: careful
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <math.h>

#define MAX_LENGTH 100
#define MIN_VALUE -100
#define MAX_VALUE 100

// A complex number struct
typedef struct {
    double real;
    double imag;
} complex;

// A function to add two complex numbers
complex add_complex(complex a, complex b) {
    return (complex) {
        a.real + b.real,
        a.imag + b.imag
    };
}

// A function to subtract one complex number from another
complex subtract_complex(complex a, complex b) {
    return (complex) {
        a.real - b.real,
        a.imag - b.imag
    };
}

// A function to multiply two complex numbers
complex multiply_complex(complex a, complex b) {
    return (complex) {
        a.real * b.real - a.imag * b.imag,
        a.real * b.imag + a.imag * b.real
    };
}

// A function to divide one complex number by another
complex divide_complex(complex a, complex b) {
    return (complex) {
        (a.real * b.real + a.imag * b.imag) / (b.real * b.real + b.imag * b.imag),
        (a.imag * b.real - a.real * b.imag) / (b.real * b.real + b.imag * b.imag)
    };
}

// A function to calculate the magnitude of a complex number
double magnitude(complex a) {
    return sqrt(a.real * a.real + a.imag * a.imag);
}

// A function to calculate the angle of a complex number
double angle(complex a) {
    return atan2(a.imag, a.real);
}

int main() {
    // Create some complex numbers
    complex c1 = {3.0, 4.0};
    complex c2 = {2.0, 1.0};
    complex c3 = {5.0, 0.0};

    // Perform some operations on the complex numbers
    complex result = add_complex(c1, c2);
    printf("Addition: %f + %fi = %f + %fi\n", c1.real, c1.imag, result.real, result.imag);

    result = subtract_complex(c1, c2);
    printf("Subtraction: %f + %fi - %f + %fi = %f + %fi\n", c1.real, c1.imag, c2.real, c2.imag, result.real, result.imag);

    result = multiply_complex(c1, c2);
    printf("Multiplication: %f + %fi x %f + %fi = %f + %fi\n", c1.real, c1.imag, c2.real, c2.imag, result.real, result.imag);

    result = divide_complex(c1, c2);
    printf("Division: %f + %fi / %f + %fi = %f + %fi\n", c1.real, c1.imag, c2.real, c2.imag, result.real, result.imag);

    double magnitude_c1 = magnitude(c1);
    double angle_c1 = angle(c1);
    printf("Magnitude of c1: %f\n", magnitude_c1);
    printf("Angle of c1: %f degrees\n", angle_c1 * 180 / M_PI);

    double magnitude_c2 = magnitude(c2);
    double angle_c2 = angle(c2);
    printf("Magnitude of c2: %f\n", magnitude_c2);
    printf("Angle of c2: %f degrees\n", angle_c2 * 180 / M_PI);

    return 0;
}