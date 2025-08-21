//GEMINI-pro DATASET v1.0 Category: Digital signal processing ; Style: satisfied
#include <stdio.h>
#include <stdlib.h>
#include <math.h>
#include <stdint.h>

#define PI 3.14159265358979323846

typedef struct {
    int16_t real;
    int16_t imag;
} complex_t;

complex_t cmplx_add(complex_t a, complex_t b) {
    complex_t result;
    result.real = a.real + b.real;
    result.imag = a.imag + b.imag;
    return result;
}

complex_t cmplx_sub(complex_t a, complex_t b) {
    complex_t result;
    result.real = a.real - b.real;
    result.imag = a.imag - b.imag;
    return result;
}

complex_t cmplx_mul(complex_t a, complex_t b) {
    complex_t result;
    result.real = a.real * b.real - a.imag * b.imag;
    result.imag = a.real * b.imag + a.imag * b.real;
    return result;
}

complex_t cmplx_div(complex_t a, complex_t b) {
    complex_t result;
    int16_t denominator = b.real * b.real + b.imag * b.imag;
    result.real = (a.real * b.real + a.imag * b.imag) / denominator;
    result.imag = (a.imag * b.real - a.real * b.imag) / denominator;
    return result;
}

complex_t cmplx_conj(complex_t a) {
    complex_t result;
    result.real = a.real;
    result.imag = -a.imag;
    return result;
}

complex_t cmplx_polar(double magnitude, double angle) {
    complex_t result;
    result.real = magnitude * cos(angle);
    result.imag = magnitude * sin(angle);
    return result;
}

complex_t cmplx_rect(double real, double imag) {
    complex_t result;
    result.real = real;
    result.imag = imag;
    return result;
}

double cmplx_mag(complex_t a) {
    return sqrt(a.real * a.real + a.imag * a.imag);
}

double cmplx_angle(complex_t a) {
    return atan2(a.imag, a.real);
}

int main() {
    // Create two complex numbers
    complex_t a = cmplx_rect(1, 2);
    complex_t b = cmplx_rect(3, 4);

    // Print the original complex numbers
    printf("a = %.1f + %.1fi\n", a.real, a.imag);
    printf("b = %.1f + %.1fi\n", b.real, b.imag);

    // Perform addition
    complex_t c = cmplx_add(a, b);
    printf("a + b = %.1f + %.1fi\n", c.real, c.imag);

    // Perform subtraction
    c = cmplx_sub(a, b);
    printf("a - b = %.1f + %.1fi\n", c.real, c.imag);

    // Perform multiplication
    c = cmplx_mul(a, b);
    printf("a * b = %.1f + %.1fi\n", c.real, c.imag);

    // Perform division
    c = cmplx_div(a, b);
    printf("a / b = %.1f + %.1fi\n", c.real, c.imag);

    // Perform conjugation
    c = cmplx_conj(a);
    printf("conj(a) = %.1f + %.1fi\n", c.real, c.imag);

    // Perform polar to rectangular conversion
    c = cmplx_polar(5, PI / 3);
    printf("polar(5, pi/3) = %.1f + %.1fi\n", c.real, c.imag);

    // Perform rectangular to polar conversion
    c = cmplx_rect(3, 4);
    printf("rect(3, 4) = %.1f + %.1fi\n", c.real, c.imag);

    // Calculate magnitude
    double mag = cmplx_mag(a);
    printf("mag(a) = %.1f\n", mag);

    // Calculate angle
    double angle = cmplx_angle(a);
    printf("angle(a) = %.1f\n", angle);

    return 0;
}