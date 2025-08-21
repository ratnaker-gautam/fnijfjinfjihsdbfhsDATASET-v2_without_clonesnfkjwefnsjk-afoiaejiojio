//LLAMA2-13B DATASET v1.0 Category: Math exercise ; Style: scalable
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <math.h>

// Define a struct for a complex number
typedef struct {
    double real;
    double imag;
} complex;

// Define a function to calculate the magnitude of a complex number
double magnitude(complex c) {
    return sqrt(c.real * c.real + c.imag * c.imag);
}

// Define a function to calculate the argument of a complex number
double argument(complex c) {
    return atan2(c.imag, c.real);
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

// Define a function to multiply two complex numbers
complex multiply(complex a, complex b) {
    return (complex) {
        a.real * b.real - a.imag * b.imag,
        a.real * b.imag + a.imag * b.real
    };
}

// Define a function to divide one complex number by another
complex divide(complex a, complex b) {
    return (complex) {
        (a.real * b.real + a.imag * b.imag) / (b.real * b.real + b.imag * b.imag),
        (a.imag * b.real - a.real * b.imag) / (b.real * b.real + b.imag * b.imag)
    };
}

// Define a function to calculate the power of a complex number
complex power(complex base, int exponent) {
    complex result = {1, 0};
    for (int i = 1; i <= exponent; i++) {
        result = multiply(result, base);
    }
    return result;
}

int main() {
    // Declare and initialize some complex numbers
    complex a = {2, 3};
    complex b = {4, 5};
    complex c = {1, 1};

    // Calculate the magnitude and argument of a
    printf("The magnitude of a is: %f\n", magnitude(a));
    printf("The argument of a is: %f\n", argument(a));

    // Add a and b
    complex d = add(a, b);
    printf("The sum of a and b is: %f + %fi\n", d.real, d.imag);

    // Subtract b from a
    complex e = subtract(a, b);
    printf("a minus b is: %f + %fi\n", e.real, e.imag);

    // Multiply a and b
    complex f = multiply(a, b);
    printf("The product of a and b is: %f + %fi\n", f.real, f.imag);

    // Divide a by b
    complex g = divide(a, b);
    printf("a divided by b is: %f + %fi\n", g.real, g.imag);

    // Calculate the power of a to the power of 3
    complex h = power(a, 3);
    printf("a to the power of 3 is: %f + %fi\n", h.real, h.imag);

    return 0;
}