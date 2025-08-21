//Falcon-180B DATASET v1.0 Category: Arithmetic ; Style: configurable
#include <stdio.h>
#include <stdlib.h>
#include <math.h>
#include <string.h>

// Define a structure for complex numbers
typedef struct {
    double real;
    double imag;
} Complex;

// Define a function for addition of complex numbers
Complex addComplex(Complex a, Complex b) {
    Complex result;
    result.real = a.real + b.real;
    result.imag = a.imag + b.imag;
    return result;
}

// Define a function for subtraction of complex numbers
Complex subComplex(Complex a, Complex b) {
    Complex result;
    result.real = a.real - b.real;
    result.imag = a.imag - b.imag;
    return result;
}

// Define a function for multiplication of complex numbers
Complex mulComplex(Complex a, Complex b) {
    Complex result;
    result.real = (a.real * b.real) - (a.imag * b.imag);
    result.imag = (a.real * b.imag) + (a.imag * b.real);
    return result;
}

// Define a function for division of complex numbers
Complex divComplex(Complex a, Complex b) {
    Complex result;
    double denominator = pow(b.real, 2) + pow(b.imag, 2);
    result.real = ((a.real * b.real) + (a.imag * b.imag)) / denominator;
    result.imag = ((a.imag * b.real) - (a.real * b.imag)) / denominator;
    return result;
}

// Define a function for printing complex numbers
void printComplex(Complex a) {
    printf("%.2lf + %.2lfi\n", a.real, a.imag);
}

int main() {
    Complex num1, num2, result;

    // Input two complex numbers
    printf("Enter the first complex number in the format'real imaginary': ");
    scanf("%lf %lf", &num1.real, &num1.imag);
    printf("Enter the second complex number in the format'real imaginary': ");
    scanf("%lf %lf", &num2.real, &num2.imag);

    // Perform arithmetic operations
    Complex sum = addComplex(num1, num2);
    Complex diff = subComplex(num1, num2);
    Complex prod = mulComplex(num1, num2);
    Complex quot = divComplex(num1, num2);

    // Print results
    printf("Sum: ");
    printComplex(sum);
    printf("Difference: ");
    printComplex(diff);
    printf("Product: ");
    printComplex(prod);
    printf("Quotient: ");
    printComplex(quot);

    return 0;
}