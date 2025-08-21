//Falcon-180B DATASET v1.0 Category: Classical Circuit Simulator ; Style: complex
#include <stdio.h>
#include <stdlib.h>
#include <math.h>
#include <complex.h>

typedef struct {
    double real;
    double imag;
} complex_t;

void print_complex(complex_t c) {
    printf("(%f,%f)", c.real, c.imag);
}

complex_t add_complex(complex_t a, complex_t b) {
    complex_t result;
    result.real = a.real + b.real;
    result.imag = a.imag + b.imag;
    return result;
}

complex_t subtract_complex(complex_t a, complex_t b) {
    complex_t result;
    result.real = a.real - b.real;
    result.imag = a.imag - b.imag;
    return result;
}

complex_t multiply_complex(complex_t a, complex_t b) {
    complex_t result;
    result.real = a.real * b.real - a.imag * b.imag;
    result.imag = a.real * b.imag + a.imag * b.real;
    return result;
}

complex_t divide_complex(complex_t a, complex_t b) {
    complex_t result;
    double denominator = b.real * b.real + b.imag * b.imag;
    result.real = (a.real * b.real + a.imag * b.imag) / denominator;
    result.imag = (b.imag * a.real - b.real * a.imag) / denominator;
    return result;
}

complex_t conjugate_complex(complex_t a) {
    complex_t result;
    result.real = a.real;
    result.imag = -a.imag;
    return result;
}

complex_t absolute_value_complex(complex_t a) {
    complex_t result;
    double magnitude = sqrt(a.real * a.real + a.imag * a.imag);
    result.real = magnitude;
    result.imag = 0;
    return result;
}

int main() {
    complex_t a, b, c, d, e, f;
    a.real = 1;
    a.imag = 2;
    b.real = 3;
    b.imag = 4;
    c = add_complex(a, b);
    d = subtract_complex(a, b);
    e = multiply_complex(a, b);
    f = divide_complex(a, b);
    printf("a = ");
    print_complex(a);
    printf("b = ");
    print_complex(b);
    printf("c = ");
    print_complex(c);
    printf("d = ");
    print_complex(d);
    printf("e = ");
    print_complex(e);
    printf("f = ");
    print_complex(f);
    printf("|a| = ");
    print_complex(absolute_value_complex(a));
    printf("|b| = ");
    print_complex(absolute_value_complex(b));
    return 0;
}