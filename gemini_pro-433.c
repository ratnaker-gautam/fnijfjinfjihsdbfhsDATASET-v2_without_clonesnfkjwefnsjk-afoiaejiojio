//GEMINI-pro DATASET v1.0 Category: Arithmetic ; Style: safe
#include <stdio.h>
#include <stdlib.h>

struct Complex {
    double real;
    double imag;
};

struct Complex addComplex(struct Complex a, struct Complex b) {
    struct Complex result;
    result.real = a.real + b.real;
    result.imag = a.imag + b.imag;
    return result;
}

struct Complex subtractComplex(struct Complex a, struct Complex b) {
    struct Complex result;
    result.real = a.real - b.real;
    result.imag = a.imag - b.imag;
    return result;
}

struct Complex multiplyComplex(struct Complex a, struct Complex b) {
    struct Complex result;
    result.real = (a.real * b.real) - (a.imag * b.imag);
    result.imag = (a.real * b.imag) + (a.imag * b.real);
    return result;
}

struct Complex divideComplex(struct Complex a, struct Complex b) {
    struct Complex result;
    double denominator = (b.real * b.real) + (b.imag * b.imag);
    result.real = ((a.real * b.real) + (a.imag * b.imag)) / denominator;
    result.imag = ((a.imag * b.real) - (a.real * b.imag)) / denominator;
    return result;
}

int main() {
    struct Complex a = {3.0, 4.0};
    struct Complex b = {5.0, 6.0};
    struct Complex result;

    result = addComplex(a, b);
    printf("(%f, %f) + (%f, %f) = (%f, %f)\n", a.real, a.imag, b.real, b.imag, result.real, result.imag);

    result = subtractComplex(a, b);
    printf("(%f, %f) - (%f, %f) = (%f, %f)\n", a.real, a.imag, b.real, b.imag, result.real, result.imag);

    result = multiplyComplex(a, b);
    printf("(%f, %f) * (%f, %f) = (%f, %f)\n", a.real, a.imag, b.real, b.imag, result.real, result.imag);

    result = divideComplex(a, b);
    printf("(%f, %f) / (%f, %f) = (%f, %f)\n", a.real, a.imag, b.real, b.imag, result.real, result.imag);

    return 0;
}