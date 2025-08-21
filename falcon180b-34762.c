//Falcon-180B DATASET v1.0 Category: Classical Circuit Simulator ; Style: grateful
#include <stdio.h>
#include <stdlib.h>
#include <math.h>
#include <time.h>
#include <complex.h>

#define PI 3.14159265358979323846

typedef struct {
    double real;
    double imag;
} complex_t;

void print_complex(complex_t c) {
    printf("%.2f + %.2fi\n", c.real, c.imag);
}

complex_t add_complex(complex_t a, complex_t b) {
    complex_t c;
    c.real = a.real + b.real;
    c.imag = a.imag + b.imag;
    return c;
}

complex_t sub_complex(complex_t a, complex_t b) {
    complex_t c;
    c.real = a.real - b.real;
    c.imag = a.imag - b.imag;
    return c;
}

complex_t mult_complex(complex_t a, complex_t b) {
    complex_t c;
    c.real = a.real * b.real - a.imag * b.imag;
    c.imag = a.real * b.imag + a.imag * b.real;
    return c;
}

complex_t div_complex(complex_t a, complex_t b) {
    double mag_b = sqrt(b.real * b.real + b.imag * b.imag);
    complex_t c;
    c.real = (a.real * b.real + a.imag * b.imag) / (mag_b * mag_b);
    c.imag = (a.imag * b.real - a.real * b.imag) / (mag_b * mag_b);
    return c;
}

int main() {
    srand(time(NULL));
    complex_t a, b, c;
    a.real = rand() % 100 - 50;
    a.imag = rand() % 100 - 50;
    b.real = rand() % 100 - 50;
    b.imag = rand() % 100 - 50;
    c = add_complex(a, b);
    printf("a = ");
    print_complex(a);
    printf("b = ");
    print_complex(b);
    printf("a + b = ");
    print_complex(c);
    c = sub_complex(a, b);
    printf("\na - b = ");
    print_complex(c);
    c = mult_complex(a, b);
    printf("\na * b = ");
    print_complex(c);
    c = div_complex(a, b);
    printf("\na / b = ");
    print_complex(c);
    return 0;
}