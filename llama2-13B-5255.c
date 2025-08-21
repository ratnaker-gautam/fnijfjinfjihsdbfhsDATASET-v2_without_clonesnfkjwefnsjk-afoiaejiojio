//LLAMA2-13B DATASET v1.0 Category: Math exercise ; Style: complex
#include <stdio.h>
#include <stdlib.h>
#include <math.h>

// Define a complex number structure
typedef struct {
    double real;
    double imag;
} complex;

// Define a function to add two complex numbers
complex add_complex(complex a, complex b) {
    complex sum = {0, 0};
    sum.real = a.real + b.real;
    sum.imag = a.imag + b.imag;
    return sum;
}

// Define a function to multiply two complex numbers
complex multiply_complex(complex a, complex b) {
    complex product = {0, 0};
    product.real = a.real * b.real - a.imag * b.imag;
    product.imag = 2 * (a.real * b.imag + a.imag * b.real);
    return product;
}

// Define a function to calculate the modulus of a complex number
double modulus_complex(complex z) {
    return sqrt(z.real * z.real + z.imag * z.imag);
}

// Define a function to calculate the argument of a complex number
double argument_complex(complex z) {
    return atan2(z.imag, z.real);
}

int main() {
    // Declare and initialize some complex numbers
    complex a = {3, 4};
    complex b = {2, 1};
    complex c = {1, 0};

    // Calculate the sum of a and b
    complex sum = add_complex(a, b);
    printf("The sum of a and b is: %c + i%c\n", sum.real, sum.imag);

    // Calculate the product of a and b
    complex product = multiply_complex(a, b);
    printf("The product of a and b is: %c + i%c\n", product.real, product.imag);

    // Calculate the modulus of c
    double modulus = modulus_complex(c);
    printf("The modulus of c is: %f\n", modulus);

    // Calculate the argument of c
    double argument = argument_complex(c);
    printf("The argument of c is: %f\n", argument);

    return 0;
}