//MISTRAL-7B DATASET v1.0 Category: Arithmetic ; Style: safe
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <math.h>
#include <stdbool.h>
#include <limits.h>

typedef struct Complex {
    double real;
    double imag;
} Complex;

void printComplex(Complex c) {
    printf("(%lf, %lf)\n", c.real, c.imag);
}

Complex addComplex(Complex a, Complex b) {
    Complex sum;
    sum.real = a.real + b.real;
    sum.imag = a.imag + b.imag;
    return sum;
}

Complex subComplex(Complex a, Complex b) {
    Complex diff;
    diff.real = a.real - b.real;
    diff.imag = a.imag - b.imag;
    return diff;
}

Complex multiplyComplex(Complex a, Complex b) {
    Complex prod;
    prod.real = a.real * b.real - a.imag * b.imag;
    prod.imag = a.real * b.imag + a.imag * b.real;
    return prod;
}

Complex divComplex(Complex a, Complex b, int *is_valid) {
    double denominator = pow(b.real, 2) + pow(b.imag, 2);
    if (denominator == 0) {
        *is_valid = false;
        return (Complex){ NAN, NAN };
    }
    Complex quotient;
    quotient.real = (a.real * b.real + a.imag * b.imag) / denominator;
    quotient.imag = (a.imag * b.real - a.real * b.imag) / denominator;
    *is_valid = true;
    return quotient;
}

Complex inputComplex() {
    Complex c;
    char str[100];
    printf("Enter complex number in the format: real+imagI (e.g. 3.5+2.1I)\n");
    scanf("%s", str);
    sscanf(str, "%lf%c%lf%c", &c.real, &c.imag, &c.imag, &c.imag);
    return c;
}

int main() {
    Complex num1, num2, sum, diff, prod, quotient;
    int is_valid;

    printf("Enter first complex number: ");
    num1 = inputComplex();
    printComplex(num1);

    printf("Enter second complex number: ");
    num2 = inputComplex();
    printComplex(num2);

    sum = addComplex(num1, num2);
    printf("Sum: ");
    printComplex(sum);

    diff = subComplex(num1, num2);
    printf("Difference: ");
    printComplex(diff);

    prod = multiplyComplex(num1, num2);
    printf("Product: ");
    printComplex(prod);

    quotient = divComplex(num1, num2, &is_valid);
    if (is_valid) {
        printf("Quotient: ");
        printComplex(quotient);
    } else {
        printf("Error: Division by zero is not allowed.\n");
    }

    return 0;
}