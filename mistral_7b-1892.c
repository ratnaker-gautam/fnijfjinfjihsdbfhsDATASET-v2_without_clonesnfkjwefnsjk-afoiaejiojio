//MISTRAL-7B DATASET v1.0 Category: Math exercise ; Style: expert-level
#include <stdio.h>
#include <math.h>

#define PI M_PI

typedef struct {
    double real;
    double imag;
} complex;

complex add(complex a, complex b) {
    complex result;
    result.real = a.real + b.real;
    result.imag = a.imag + b.imag;
    return result;
}

complex sub(complex a, complex b) {
    complex result;
    result.real = a.real - b.real;
    result.imag = a.imag - b.imag;
    return result;
}

complex mul(complex a, complex b) {
    complex result;
    result.real = a.real * b.real - a.imag * b.imag;
    result.imag = a.real * b.imag + a.imag * b.real;
    return result;
}

double mag(complex z) {
    return sqrt(z.real * z.real + z.imag * z.imag);
}

double arg(complex z) {
    double phi;
    if (z.imag == 0) {
        if (z.real > 0)
            phi = 0;
        else
            phi = PI;
    } else {
        phi = atan2(z.imag, z.real);
    }
    return phi;
}

void print_complex(complex z) {
    printf("(%lf, %lf)", z.real, z.imag);
}

int main() {
    complex num1 = {1.0, 2.0};
    complex num2 = {3.0, 4.0};
    complex sum, diff, prod;

    sum = add(num1, num2);
    diff = sub(num1, num2);
    prod = mul(num1, num2);

    printf("Num1: ");
    print_complex(num1);
    printf(", Num2: ");
    print_complex(num2);
    printf("\nSum: ");
    print_complex(sum);
    printf(", Difference: ");
    print_complex(diff);
    printf(", Product: ");
    print_complex(prod);
    printf("\nMagnitude of Num1: %.2lf", mag(num1));
    printf(", Argument of Num1: %.2lf", arg(num1));

    return 0;
}