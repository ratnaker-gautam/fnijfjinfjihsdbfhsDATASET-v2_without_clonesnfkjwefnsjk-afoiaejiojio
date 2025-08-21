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

// Define a function to add two complex numbers
complex add_complex(complex a, complex b) {
    complex sum;
    sum.real = a.real + b.real;
    sum.imag = a.imag + b.imag;
    return sum;
}

// Define a function to multiply two complex numbers
complex multiply_complex(complex a, complex b) {
    complex product;
    product.real = a.real * b.real - a.imag * b.imag;
    product.imag = a.real * b.imag + a.imag * b.real;
    return product;
}

// Define a function to calculate the magnitude of a complex number
double magnitude(complex a) {
    return sqrt(a.real * a.real + a.imag * a.imag);
}

// Define a function to calculate the argument of a complex number
double argument(complex a) {
    return atan2(a.imag, a.real);
}

// Define a function to calculate the polar form of a complex number
void polar_form(complex a) {
    double mag = magnitude(a);
    double arg = argument(a);
    printf("The polar form of %f + %fi is %f + %fi\n", a.real, a.imag, mag * cos(arg), mag * sin(arg));
}

int main() {
    complex a = {3, 4};
    complex b = {2, 1};
    complex c = add_complex(a, b);
    complex d = multiply_complex(c, a);
    double mag_c = magnitude(c);
    double arg_c = argument(c);
    polar_form(c);
    polar_form(d);
    return 0;
}