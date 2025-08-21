//GEMINI-pro DATASET v1.0 Category: Math exercise ; Style: decentralized
#include <stdio.h>
#include <stdlib.h>
#include <math.h>

// Define a custom data type for complex numbers
typedef struct {
    double real;
    double imag;
} complex_t;

// Define a function to add two complex numbers
complex_t add_complex(complex_t a, complex_t b) {
    complex_t result;
    result.real = a.real + b.real;
    result.imag = a.imag + b.imag;
    return result;
}

// Define a function to subtract two complex numbers
complex_t subtract_complex(complex_t a, complex_t b) {
    complex_t result;
    result.real = a.real - b.real;
    result.imag = a.imag - b.imag;
    return result;
}

// Define a function to multiply two complex numbers
complex_t multiply_complex(complex_t a, complex_t b) {
    complex_t result;
    result.real = a.real * b.real - a.imag * b.imag;
    result.imag = a.imag * b.real + a.real * b.imag;
    return result;
}

// Define a function to divide two complex numbers
complex_t divide_complex(complex_t a, complex_t b) {
    complex_t result;
    double denominator = b.real * b.real + b.imag * b.imag;
    result.real = (a.real * b.real + a.imag * b.imag) / denominator;
    result.imag = (a.imag * b.real - a.real * b.imag) / denominator;
    return result;
}

// Define a function to calculate the magnitude of a complex number
double magnitude_complex(complex_t a) {
    return sqrt(a.real * a.real + a.imag * a.imag);
}

// Define a function to calculate the argument of a complex number
double argument_complex(complex_t a) {
    return atan2(a.imag, a.real);
}

// Define a function to print a complex number
void print_complex(complex_t a) {
    printf("(%f, %f)\n", a.real, a.imag);
}

// Define a function to test the complex number operations
void test_complex() {
    complex_t a = {1.0, 2.0};
    complex_t b = {3.0, 4.0};

    printf("a = ");
    print_complex(a);
    printf("b = ");
    print_complex(b);

    printf("a + b = ");
    print_complex(add_complex(a, b));

    printf("a - b = ");
    print_complex(subtract_complex(a, b));

    printf("a * b = ");
    print_complex(multiply_complex(a, b));

    printf("a / b = ");
    print_complex(divide_complex(a, b));

    printf("Magnitude of a = %f\n", magnitude_complex(a));
    printf("Argument of a = %f\n", argument_complex(a));
}

int main() {
    test_complex();
    return 0;
}