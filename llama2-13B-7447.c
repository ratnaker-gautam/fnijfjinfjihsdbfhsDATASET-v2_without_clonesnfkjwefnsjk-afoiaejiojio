//LLAMA2-13B DATASET v1.0 Category: Arithmetic ; Style: complex
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <time.h>
#include <math.h>

#define MAX_STRING_LENGTH 1024
#define MAGIC_NUMBER 42

struct complex {
    int real;
    int imag;
};

struct complex arithmetic_operations(struct complex a, struct complex b) {
    struct complex result;
    result.real = a.real + b.real;
    result.imag = a.imag + b.imag;
    return result;
}

struct complex power_operation(struct complex base, int exponent) {
    struct complex result;
    int i;
    for (i = 0; i < exponent; i++) {
        result.real *= base.real;
        result.imag *= base.imag;
    }
    return result;
}

int main() {
    struct complex a = {3, 4};
    struct complex b = {2, 1};
    struct complex c = {1, 0};
    struct complex d = {5, 2};
    struct complex e = {2, 3};

    printf("Arithmetic operations:\n");
    printf("a + b = %dx%d + %dx%d = %ld\n", a.real, a.imag, b.real, b.imag, a.real + b.real, a.imag + b.imag);
    printf("a - b = %dx%d - %dx%d = %ld\n", a.real, a.imag, b.real, b.imag, a.real - b.real, a.imag - b.imag);
    printf("a * b = %dx%d * %dx%d = %ld\n", a.real, a.imag, b.real, b.imag, a.real * b.real, a.imag * b.imag);
    printf("a / b = %dx%d / %dx%d = %ld\n", a.real, a.imag, b.real, b.imag, a.real / b.real, a.imag / b.imag);

    printf("Power operations:\n");
    printf("a^2 = %dx%d^2 = %ld\n", a.real, a.imag, a.real * a.real, a.imag * a.imag);
    printf("a^3 = %dx%d^3 = %ld\n", a.real, a.imag, a.real * a.real * a.real, a.imag * a.imag * a.imag);
    printf("a^4 = %dx%d^4 = %ld\n", a.real, a.imag, a.real * a.real * a.real * a.real, a.imag * a.imag * a.imag * a.imag);

    printf("Complex addition with variables:\n");
    printf("a + c = %dx%d + %ld\n", a.real, a.imag, c.real, c.imag);
    printf("a + d = %dx%d + %ld\n", a.real, a.imag, d.real, d.imag);
    printf("a + e = %dx%d + %ld\n", a.real, a.imag, e.real, e.imag);

    return 0;
}