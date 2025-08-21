//LLAMA2-13B DATASET v1.0 Category: Math exercise ; Style: detailed
#include <stdio.h>
#include <stdlib.h>
#include <math.h>

// Define a structure to represent a complex number
typedef struct {
    double real;
    double imag;
} complex;

// Define a function to calculate the magnitude of a complex number
double magnitude(complex z) {
    return sqrt(z.real * z.real + z.imag * z.imag);
}

// Define a function to calculate the angle of a complex number
double angle(complex z) {
    return atan2(z.imag, z.real);
}

// Define a function to add two complex numbers
complex add(complex a, complex b) {
    return (complex) {
        a.real + b.real,
        a.imag + b.imag
    };
}

// Define a function to subtract one complex number from another
complex subtract(complex a, complex b) {
    return (complex) {
        a.real - b.real,
        a.imag - b.imag
    };
}

// Define a function to multiply a complex number by a scalar
complex scalar_mult(complex z, double c) {
    return (complex) {
        z.real * c,
        z.imag * c
    };
}

// Define a function to divide a complex number by a scalar
complex scalar_div(complex z, double c) {
    return (complex) {
        z.real / c,
        z.imag / c
    };
}

// Define a function to calculate the greatest common divisor of two integers
int gcd(int a, int b) {
    return b == 0 ? a : gcd(b, a % b);
}

int main() {
    // Complex number calculations
    complex z1 = (complex) {3, 4};
    complex z2 = (complex) {2, 1};
    complex z3 = add(z1, z2);
    complex z4 = subtract(z1, z2);
    complex z5 = scalar_mult(z3, 2);
    complex z6 = scalar_div(z5, 2);

    // Print the results
    printf("z3 = %f + %fi\n", z3.real, z3.imag);
    printf("z4 = %f - %fi\n", z4.real, z4.imag);
    printf("z5 = %f * 2 + %fi\n", z5.real, z5.imag);
    printf("z6 = %f / 2 + %fi\n", z6.real, z6.imag);

    // Calculate the greatest common divisor of two integers
    int a = 12, b = 15;
    int gcd_result = gcd(a, b);
    printf("GCD(12, 15) = %d\n", gcd_result);

    return 0;
}