//Falcon-180B DATASET v1.0 Category: Math exercise ; Style: complex
#include <stdio.h>
#include <stdlib.h>
#include <math.h>

#define PI 3.14159265358979323846
#define EPSILON 0.0000001

typedef struct {
    double x;
    double y;
} complex_t;

complex_t add(complex_t a, complex_t b) {
    return (complex_t) { a.x + b.x, a.y + b.y };
}

complex_t subtract(complex_t a, complex_t b) {
    return (complex_t) { a.x - b.x, a.y - b.y };
}

complex_t multiply(complex_t a, complex_t b) {
    return (complex_t) { a.x * b.x - a.y * b.y, a.x * b.y + a.y * b.x };
}

complex_t conjugate(complex_t a) {
    return (complex_t) { a.x, -a.y };
}

double magnitude(complex_t a) {
    return sqrt(pow(a.x, 2) + pow(a.y, 2));
}

double phase(complex_t a) {
    return atan2(a.y, a.x);
}

int is_zero(complex_t a, double epsilon) {
    return (fabs(a.x) < epsilon && fabs(a.y) < epsilon);
}

int main() {
    complex_t a = { 1, 2 };
    complex_t b = { 3, 4 };
    complex_t c;
    double epsilon = 0.000001;

    c = add(a, b);
    printf("a + b = %f + %fi\n", c.x, c.y);

    c = subtract(a, b);
    printf("a - b = %f + %fi\n", c.x, c.y);

    c = multiply(a, b);
    printf("a * b = %f + %fi\n", c.x, c.y);

    c = conjugate(a);
    printf("conjugate(a) = %f + %fi\n", c.x, c.y);

    double magnitude_a = magnitude(a);
    printf("|a| = %f\n", magnitude_a);

    double phase_a = phase(a);
    printf("arg(a) = %f\n", phase_a);

    if (is_zero(a, epsilon)) {
        printf("a is zero\n");
    } else {
        printf("a is not zero\n");
    }

    return 0;
}