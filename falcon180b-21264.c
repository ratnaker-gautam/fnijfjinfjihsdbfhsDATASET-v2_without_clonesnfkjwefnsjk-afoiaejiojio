//Falcon-180B DATASET v1.0 Category: Arithmetic ; Style: dynamic
#include <stdio.h>
#include <stdlib.h>

// Define a structure to hold a complex number
typedef struct {
    double real;
    double imag;
} Complex;

// Function to add two complex numbers
Complex addComplex(Complex a, Complex b) {
    Complex result;
    result.real = a.real + b.real;
    result.imag = a.imag + b.imag;
    return result;
}

// Function to subtract two complex numbers
Complex subtractComplex(Complex a, Complex b) {
    Complex result;
    result.real = a.real - b.real;
    result.imag = a.imag - b.imag;
    return result;
}

// Function to multiply two complex numbers
Complex multiplyComplex(Complex a, Complex b) {
    Complex result;
    result.real = a.real * b.real - a.imag * b.imag;
    result.imag = a.real * b.imag + a.imag * b.real;
    return result;
}

// Function to divide two complex numbers
Complex divideComplex(Complex a, Complex b) {
    double denominator = b.real * b.real + b.imag * b.imag;
    Complex result;
    result.real = (a.real * b.real + a.imag * b.imag) / denominator;
    result.imag = (a.imag * b.real - a.real * b.imag) / denominator;
    return result;
}

// Function to print a complex number
void printComplex(Complex c) {
    printf("%.2f + %.2fi\n", c.real, c.imag);
}

int main() {
    Complex a, b, sum, diff, prod, quot;

    // Initialize two complex numbers
    a.real = 3.5;
    a.imag = 2.1;
    b.real = 1.2;
    b.imag = 4.3;

    // Perform arithmetic operations on complex numbers
    sum = addComplex(a, b);
    diff = subtractComplex(a, b);
    prod = multiplyComplex(a, b);
    quot = divideComplex(a, b);

    // Print the results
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