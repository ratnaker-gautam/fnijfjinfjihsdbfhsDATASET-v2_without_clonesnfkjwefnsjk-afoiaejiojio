//GEMINI-pro DATASET v1.0 Category: Math exercise ; Style: protected
#include <stdio.h>
#include <stdlib.h>
#include <math.h>

typedef struct complex {
    double real;
    double imag;
} complex;

complex add_complex(complex a, complex b) {
    complex c;
    c.real = a.real + b.real;
    c.imag = a.imag + b.imag;
    return c;
}

complex subtract_complex(complex a, complex b) {
    complex c;
    c.real = a.real - b.real;
    c.imag = a.imag - b.imag;
    return c;
}

complex multiply_complex(complex a, complex b) {
    complex c;
    c.real = a.real * b.real - a.imag * b.imag;
    c.imag = a.real * b.imag + a.imag * b.real;
    return c;
}

complex divide_complex(complex a, complex b) {
    complex c;
    double denom = b.real * b.real + b.imag * b.imag;
    c.real = (a.real * b.real + a.imag * b.imag) / denom;
    c.imag = (a.imag * b.real - a.real * b.imag) / denom;
    return c;
}

int main() {
    complex a, b, c;
    a.real = 1;
    a.imag = 2;
    b.real = 3;
    b.imag = 4;

    c = add_complex(a, b);
    printf("The sum of the complex numbers is: %.2f + %.2fi\n", c.real, c.imag);

    c = subtract_complex(a, b);
    printf("The difference of the complex numbers is: %.2f + %.2fi\n", c.real, c.imag);

    c = multiply_complex(a, b);
    printf("The product of the complex numbers is: %.2f + %.2fi\n", c.real, c.imag);

    c = divide_complex(a, b);
    printf("The quotient of the complex numbers is: %.2f + %.2fi\n", c.real, c.imag);

    return 0;
}