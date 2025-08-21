//GEMINI-pro DATASET v1.0 Category: Math exercise ; Style: future-proof
#include <stdio.h>
#include <stdlib.h>
#include <math.h>

#define PI 3.14159265358979323846

typedef struct complex {
    double real;
    double imag;
} complex;

complex add(complex a, complex b) {
    complex c;
    c.real = a.real + b.real;
    c.imag = a.imag + b.imag;
    return c;
}

complex subtract(complex a, complex b) {
    complex c;
    c.real = a.real - b.real;
    c.imag = a.imag - b.imag;
    return c;
}

complex multiply(complex a, complex b) {
    complex c;
    c.real = a.real * b.real - a.imag * b.imag;
    c.imag = a.real * b.imag + a.imag * b.real;
    return c;
}

complex divide(complex a, complex b) {
    complex c;
    double denom = b.real * b.real + b.imag * b.imag;
    c.real = (a.real * b.real + a.imag * b.imag) / denom;
    c.imag = (a.imag * b.real - a.real * b.imag) / denom;
    return c;
}

complex conjugate(complex a) {
    complex c;
    c.real = a.real;
    c.imag = -a.imag;
    return c;
}

double magnitude(complex a) {
    return sqrt(a.real * a.real + a.imag * a.imag);
}

double angle(complex a) {
    return atan2(a.imag, a.real);
}

complex cis(double angle) {
    complex c;
    c.real = cos(angle);
    c.imag = sin(angle);
    return c;
}

int main() {
    complex a = {1, 2};
    complex b = {3, 4};

    printf("a + b = ");
    complex c = add(a, b);
    printf("(%f, %f)\n", c.real, c.imag);

    printf("a - b = ");
    c = subtract(a, b);
    printf("(%f, %f)\n", c.real, c.imag);

    printf("a * b = ");
    c = multiply(a, b);
    printf("(%f, %f)\n", c.real, c.imag);

    printf("a / b = ");
    c = divide(a, b);
    printf("(%f, %f)\n", c.real, c.imag);

    printf("Conjugate of a = ");
    c = conjugate(a);
    printf("(%f, %f)\n", c.real, c.imag);

    printf("Magnitude of a = %f\n", magnitude(a));

    printf("Angle of a = %f radians\n", angle(a));

    printf("cis(PI/2) = ");
    c = cis(PI / 2);
    printf("(%f, %f)\n", c.real, c.imag);

    return 0;
}