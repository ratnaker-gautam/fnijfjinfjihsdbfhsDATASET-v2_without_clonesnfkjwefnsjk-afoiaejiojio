//GEMINI-pro DATASET v1.0 Category: Classical Circuit Simulator ; Style: Claude Shannon
#include <stdio.h>
#include <math.h>

#define PI 3.14159265358979323846

typedef struct {
    double real;
    double imag;
} complex_t;

complex_t complex_add(complex_t a, complex_t b) {
    complex_t c;
    c.real = a.real + b.real;
    c.imag = a.imag + b.imag;
    return c;
}

complex_t complex_sub(complex_t a, complex_t b) {
    complex_t c;
    c.real = a.real - b.real;
    c.imag = a.imag - b.imag;
    return c;
}

complex_t complex_mul(complex_t a, complex_t b) {
    complex_t c;
    c.real = a.real * b.real - a.imag * b.imag;
    c.imag = a.real * b.imag + a.imag * b.real;
    return c;
}

complex_t complex_div(complex_t a, complex_t b) {
    complex_t c;
    double denom = b.real * b.real + b.imag * b.imag;
    c.real = (a.real * b.real + a.imag * b.imag) / denom;
    c.imag = (a.imag * b.real - a.real * b.imag) / denom;
    return c;
}

complex_t complex_exp(complex_t z) {
    complex_t c;
    c.real = exp(z.real) * cos(z.imag);
    c.imag = exp(z.real) * sin(z.imag);
    return c;
}

complex_t complex_log(complex_t z) {
    complex_t c;
    c.real = log(sqrt(z.real * z.real + z.imag * z.imag));
    c.imag = atan2(z.imag, z.real);
    return c;
}

complex_t complex_sqrt(complex_t z) {
    complex_t c;
    double r = sqrt(z.real * z.real + z.imag * z.imag);
    c.real = sqrt((r + z.real) / 2);
    c.imag = sqrt((r - z.real) / 2) * (z.imag / fabs(z.imag));
    return c;
}

complex_t complex_pow(complex_t a, complex_t b) {
    complex_t c;
    c.real = pow(a.real, b.real) * exp(-b.imag * log(a.real));
    c.imag = pow(a.real, b.imag) * exp(b.real * log(a.real)) * (a.imag / fabs(a.imag));
    return c;
}

int main() {
    complex_t a, b, c;

    a.real = 1;
    a.imag = 2;

    b.real = 3;
    b.imag = 4;

    c = complex_add(a, b);
    printf("a + b = (%f, %f)\n", c.real, c.imag);

    c = complex_sub(a, b);
    printf("a - b = (%f, %f)\n", c.real, c.imag);

    c = complex_mul(a, b);
    printf("a * b = (%f, %f)\n", c.real, c.imag);

    c = complex_div(a, b);
    printf("a / b = (%f, %f)\n", c.real, c.imag);

    c = complex_exp(a);
    printf("exp(a) = (%f, %f)\n", c.real, c.imag);

    c = complex_log(a);
    printf("log(a) = (%f, %f)\n", c.real, c.imag);

    c = complex_sqrt(a);
    printf("sqrt(a) = (%f, %f)\n", c.real, c.imag);

    c = complex_pow(a, b);
    printf("a ^ b = (%f, %f)\n", c.real, c.imag);

    return 0;
}