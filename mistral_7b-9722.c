//MISTRAL-7B DATASET v1.0 Category: Arithmetic ; Style: synchronous
#include <stdio.h>
#include <complex.h>

#define MAX_LEN 50

typedef struct {
    double real;
    double imag;
} complex_t;

void printComplex(complex_t num) {
    if (num.imag >= 0)
        printf("%.2f + %.2fi\n", num.real, num.imag);
    else
        printf("%.2f - %.2fi\n", num.real, -num.imag);
}

complex_t addComplex(complex_t num1, complex_t num2) {
    complex_t result;
    result.real = num1.real + num2.real;
    result.imag = num1.imag + num2.imag;
    return result;
}

complex_t subComplex(complex_t num1, complex_t num2) {
    complex_t result;
    result.real = num1.real - num2.real;
    result.imag = num1.imag - num2.imag;
    return result;
}

complex_t mulComplex(complex_t num1, complex_t num2) {
    complex_t result;
    result.real = num1.real * num2.real - num1.imag * num2.imag;
    result.imag = num1.real * num2.imag + num1.imag * num2.real;
    return result;
}

complex_t divComplex(complex_t num1, complex_t num2) {
    double denominator = num2.real * num2.real + num2.imag * num2.imag;
    complex_t result;

    result.real = ((num1.real * num2.real + num1.imag * num2.imag) / denominator);
    result.imag = ((num1.imag * num2.real - num1.real * num2.imag) / denominator);

    return result;
}

int main() {
    complex_t num1, num2, result;

    printf("Enter the real and imaginary parts of the first complex number: ");
    scanf("%lf %lf", &num1.real, &num1.imag);

    printf("Enter the real and imaginary parts of the second complex number: ");
    scanf("%lf %lf", &num2.real, &num2.imag);

    printf("\nSum:\n");
    result = addComplex(num1, num2);
    printComplex(result);

    printf("\nDifference:\n");
    result = subComplex(num1, num2);
    printComplex(result);

    printf("\nProduct:\n");
    result = mulComplex(num1, num2);
    printComplex(result);

    printf("\nQuotient:\n");
    num2.imag = 0; // Ensure denominator is real for division
    result = divComplex(num1, num2);
    printComplex(result);

    return 0;
}