//GEMINI-pro DATASET v1.0 Category: Math exercise ; Style: creative
#include <stdio.h>
#include <stdlib.h>
#include <math.h>

// A structure to represent a complex number
typedef struct {
    double real;
    double imaginary;
} complex;

// A function to add two complex numbers
complex add_complex(complex a, complex b) {
    complex result;
    result.real = a.real + b.real;
    result.imaginary = a.imaginary + b.imaginary;
    return result;
}

// A function to subtract two complex numbers
complex subtract_complex(complex a, complex b) {
    complex result;
    result.real = a.real - b.real;
    result.imaginary = a.imaginary - b.imaginary;
    return result;
}

// A function to multiply two complex numbers
complex multiply_complex(complex a, complex b) {
    complex result;
    result.real = a.real * b.real - a.imaginary * b.imaginary;
    result.imaginary = a.real * b.imaginary + a.imaginary * b.real;
    return result;
}

// A function to divide two complex numbers
complex divide_complex(complex a, complex b) {
    complex result;
    double denominator = b.real * b.real + b.imaginary * b.imaginary;
    result.real = (a.real * b.real + a.imaginary * b.imaginary) / denominator;
    result.imaginary = (a.imaginary * b.real - a.real * b.imaginary) / denominator;
    return result;
}

// A function to print a complex number
void print_complex(complex a) {
    printf("(%f, %f)\n", a.real, a.imaginary);
}

int main() {
    // Create two complex numbers
    complex a = {1.0, 2.0};
    complex b = {3.0, 4.0};

    // Print the two complex numbers
    printf("a = ");
    print_complex(a);
    printf("b = ");
    print_complex(b);

    // Add the two complex numbers
    complex sum = add_complex(a, b);

    // Print the sum of the two complex numbers
    printf("a + b = ");
    print_complex(sum);

    // Subtract the two complex numbers
    complex difference = subtract_complex(a, b);

    // Print the difference of the two complex numbers
    printf("a - b = ");
    print_complex(difference);

    // Multiply the two complex numbers
    complex product = multiply_complex(a, b);

    // Print the product of the two complex numbers
    printf("a * b = ");
    print_complex(product);

    // Divide the two complex numbers
    complex quotient = divide_complex(a, b);

    // Print the quotient of the two complex numbers
    printf("a / b = ");
    print_complex(quotient);

    return 0;
}