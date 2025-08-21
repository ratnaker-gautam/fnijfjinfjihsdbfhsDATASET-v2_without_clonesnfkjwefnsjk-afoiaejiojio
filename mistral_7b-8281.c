//MISTRAL-7B DATASET v1.0 Category: Arithmetic ; Style: interoperable
#include <stdio.h>
#include <stdlib.h>
#include <complex.h>

typedef struct ComplexComplex {
    double real;
    double imag;
} complex_t;

complex_t complex_add(complex_t a, complex_t b);
complex_t complex_sub(complex_t a, complex_t b);
complex_t complex_mul(complex_t a, complex_t b);
complex_t complex_div(complex_t a, complex_t b);

void print_complex(complex_t c) {
    printf("(%lf, %lf)", c.real, c.imag);
}

complex_t read_complex() {
    complex_t complex_num;
    printf("Enter the real part: ");
    scanf("%lf", &complex_num.real);
    printf("Enter the imaginary part: ");
    scanf("%lf", &complex_num.imag);
    return complex_num;
}

int main() {
    complex_t num1, num2, result;

    num1 = read_complex();
    printf("First complex number: ");
    print_complex(num1);
    printf("\n");

    num2 = read_complex();
    printf("Second complex number: ");
    print_complex(num2);
    printf("\n");

    result = complex_add(num1, num2);
    printf("Sum: ");
    print_complex(result);
    printf("\n");

    result = complex_sub(num1, num2);
    printf("Difference: ");
    print_complex(result);
    printf("\n");

    result = complex_mul(num1, num2);
    printf("Product: ");
    print_complex(result);
    printf("\n");

    if (num2.imag == 0) {
        result = complex_div(num1, num2);
        printf("Quotient: ");
        print_complex(result);
        printf("\n");
    } else {
        printf("Error: Division by complex number with non-zero imaginary part is undefined.\n");
    }

    return 0;
}

complex_t complex_add(complex_t a, complex_t b) {
    complex_t result;
    result.real = a.real + b.real;
    result.imag = a.imag + b.imag;
    return result;
}

complex_t complex_sub(complex_t a, complex_t b) {
    complex_t result;
    result.real = a.real - b.real;
    result.imag = a.imag - b.imag;
    return result;
}

complex_t complex_mul(complex_t a, complex_t b) {
    complex_t result;
    result.real = a.real * b.real - a.imag * b.imag;
    result.imag = a.real * b.imag + a.imag * b.real;
    return result;
}

complex_t complex_div(complex_t a, complex_t b) {
    complex_t result;
    double denominator = pow(b.real, 2) + pow(b.imag, 2);
    result.real = (a.real * b.real + a.imag * b.imag) / denominator;
    result.imag = (a.imag * b.real - a.real * b.imag) / denominator;
    return result;
}