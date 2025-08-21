//LLAMA2-13B DATASET v1.0 Category: Math exercise ; Style: thoughtful
#include <stdio.h>
#include <stdlib.h>
#include <math.h>

// Define a complex number structure
typedef struct {
    int real;
    int imag;
} complex;

// Define a function to add two complex numbers
complex add(complex a, complex b) {
    complex result;
    result.real = a.real + b.real;
    result.imag = a.imag + b.imag;
    return result;
}

// Define a function to multiply two complex numbers
complex multiply(complex a, complex b) {
    complex result;
    result.real = a.real * b.real - a.imag * b.imag;
    result.imag = a.real * b.imag + a.imag * b.real;
    return result;
}

// Define a function to calculate the magnitude of a complex number
double magnitude(complex a) {
    return sqrt(a.real * a.real + a.imag * a.imag);
}

// Define a function to calculate the angle of a complex number
double angle(complex a) {
    return atan2(a.imag, a.real);
}

int main() {
    complex a = {3, 4};
    complex b = {2, 1};
    complex c = add(a, b);
    complex d = multiply(a, b);
    double magnitude_a = magnitude(a);
    double angle_a = angle(a);
    double magnitude_c = magnitude(c);
    double angle_c = angle(c);

    printf("The sum of a and b is: %c + %c = %c\n", a.real, b.real, c.real);
    printf("The product of a and b is: %c * %c = %c\n", a.real, b.real, d.real);
    printf("The magnitude of a is: %f\n", magnitude_a);
    printf("The angle of a is: %f degrees\n", angle_a);
    printf("The magnitude of c is: %f\n", magnitude_c);
    printf("The angle of c is: %f degrees\n", angle_c);

    return 0;
}