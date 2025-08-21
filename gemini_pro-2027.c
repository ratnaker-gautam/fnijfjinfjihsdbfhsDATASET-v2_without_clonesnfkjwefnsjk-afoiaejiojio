//GEMINI-pro DATASET v1.0 Category: Performance-Critical Component ; Style: minimalist
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <math.h>

#define PI 3.14159265358979323846

typedef struct complex_num {
    double real;
    double imaginary;
} complex_num;

complex_num c_add(complex_num a, complex_num b) {
    complex_num result;
    result.real = a.real + b.real;
    result.imaginary = a.imaginary + b.imaginary;
    return result;
}

complex_num c_sub(complex_num a, complex_num b) {
    complex_num result;
    result.real = a.real - b.real;
    result.imaginary = a.imaginary - b.imaginary;
    return result;
}

complex_num c_mul(complex_num a, complex_num b) {
    complex_num result;
    result.real = a.real * b.real - a.imaginary * b.imaginary;
    result.imaginary = a.real * b.imaginary + a.imaginary * b.real;
    return result;
}

complex_num c_div(complex_num a, complex_num b) {
    complex_num result;
    double denom = b.real * b.real + b.imaginary * b.imaginary;
    result.real = (a.real * b.real + a.imaginary * b.imaginary) / denom;
    result.imaginary = (a.imaginary * b.real - a.real * b.imaginary) / denom;
    return result;
}

complex_num c_exp(complex_num z) {
    complex_num result;
    result.real = exp(z.real) * cos(z.imaginary);
    result.imaginary = exp(z.real) * sin(z.imaginary);
    return result;
}

complex_num c_log(complex_num z) {
    complex_num result;
    result.real = log(sqrt(z.real * z.real + z.imaginary * z.imaginary));
    result.imaginary = atan2(z.imaginary, z.real);
    return result;
}

complex_num c_sin(complex_num z) {
    complex_num result;
    result.real = sin(z.real) * cosh(z.imaginary);
    result.imaginary = cos(z.real) * sinh(z.imaginary);
    return result;
}

complex_num c_cos(complex_num z) {
    complex_num result;
    result.real = cos(z.real) * cosh(z.imaginary);
    result.imaginary = -sin(z.real) * sinh(z.imaginary);
    return result;
}

complex_num c_tan(complex_num z) {
    complex_num result;
    result.real = sin(2 * z.real) / (cos(2 * z.real) + cosh(2 * z.imaginary));
    result.imaginary = sinh(2 * z.imaginary) / (cos(2 * z.real) + cosh(2 * z.imaginary));
    return result;
}

int main() {
    complex_num a, b, result;
    a.real = 1;
    a.imaginary = 2;
    b.real = 3;
    b.imaginary = 4;

    result = c_add(a, b);
    printf("a + b = (%f, %f)\n", result.real, result.imaginary);

    result = c_sub(a, b);
    printf("a - b = (%f, %f)\n", result.real, result.imaginary);

    result = c_mul(a, b);
    printf("a * b = (%f, %f)\n", result.real, result.imaginary);

    result = c_div(a, b);
    printf("a / b = (%f, %f)\n", result.real, result.imaginary);

    result = c_exp(a);
    printf("exp(a) = (%f, %f)\n", result.real, result.imaginary);

    result = c_log(b);
    printf("log(b) = (%f, %f)\n", result.real, result.imaginary);

    result = c_sin(a);
    printf("sin(a) = (%f, %f)\n", result.real, result.imaginary);

    result = c_cos(a);
    printf("cos(a) = (%f, %f)\n", result.real, result.imaginary);

    result = c_tan(a);
    printf("tan(a) = (%f, %f)\n", result.real, result.imaginary);

    return 0;
}