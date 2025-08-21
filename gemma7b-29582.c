//Gemma-7B DATASET v1.0 Category: Audio processing ; Style: Donald Knuth
#include <stdio.h>
#include <stdlib.h>
#include <math.h>

#define MAX_SIZE 1024

typedef struct Complex {
    double re;
    double im;
} Complex;

Complex cmp_add(Complex a, Complex b) {
    Complex c;
    c.re = a.re + b.re;
    c.im = a.im + b.im;
    return c;
}

Complex cmp_sub(Complex a, Complex b) {
    Complex c;
    c.re = a.re - b.re;
    c.im = a.im - b.im;
    return c;
}

Complex cmp_mul(Complex a, Complex b) {
    Complex c;
    c.re = a.re * b.re - a.im * b.im;
    c.im = a.re * b.im + a.im * b.re;
    return c;
}

Complex cmp_div(Complex a, Complex b) {
    Complex c;
    double mag_b = sqrt(b.re * b.re + b.im * b.im);
    c.re = (a.re * b.re + a.im * b.im) / mag_b;
    c.im = (a.im * b.re - a.re * b.im) / mag_b;
    return c;
}

int main() {
    Complex a, b, c;
    a.re = 3.0;
    a.im = 4.0;
    b.re = 5.0;
    b.im = 6.0;

    c = cmp_add(a, b);
    printf("c = %.2f + %.2fi\n", c.re, c.im);

    c = cmp_sub(a, b);
    printf("c = %.2f + %.2fi\n", c.re, c.im);

    c = cmp_mul(a, b);
    printf("c = %.2f + %.2fi\n", c.re, c.im);

    c = cmp_div(a, b);
    printf("c = %.2f + %.2fi\n", c.re, c.im);

    return 0;
}