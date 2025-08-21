//GEMINI-pro DATASET v1.0 Category: Arithmetic ; Style: standalone
#include <stdio.h>
#include <stdlib.h>
#include <math.h>

// Define a custom data type to represent complex numbers
typedef struct {
    double real;
    double imaginary;
} Complex;

// Function to add two complex numbers
Complex addComplex(Complex c1, Complex c2) {
    Complex result;
    result.real = c1.real + c2.real;
    result.imaginary = c1.imaginary + c2.imaginary;
    return result;
}

// Function to subtract two complex numbers
Complex subtractComplex(Complex c1, Complex c2) {
    Complex result;
    result.real = c1.real - c2.real;
    result.imaginary = c1.imaginary - c2.imaginary;
    return result;
}

// Function to multiply two complex numbers
Complex multiplyComplex(Complex c1, Complex c2) {
    Complex result;
    result.real = c1.real * c2.real - c1.imaginary * c2.imaginary;
    result.imaginary = c1.real * c2.imaginary + c1.imaginary * c2.real;
    return result;
}

// Function to divide two complex numbers
Complex divideComplex(Complex c1, Complex c2) {
    Complex result;
    double denominator = c2.real * c2.real + c2.imaginary * c2.imaginary;
    result.real = (c1.real * c2.real + c1.imaginary * c2.imaginary) / denominator;
    result.imaginary = (c1.imaginary * c2.real - c1.real * c2.imaginary) / denominator;
    return result;
}

// Function to calculate the absolute value of a complex number
double absoluteValueComplex(Complex c) {
    return sqrt(c.real * c.real + c.imaginary * c.imaginary);
}

// Function to print a complex number
void printComplex(Complex c) {
    printf("(%f, %fi)", c.real, c.imaginary);
}

// Main function
int main() {
    // Create two complex numbers
    Complex c1 = {1, 2};
    Complex c2 = {3, 4};

    // Add the two complex numbers
    Complex resultAdd = addComplex(c1, c2);
    printf("Addition: ");
    printComplex(resultAdd);
    printf("\n");

    // Subtract the two complex numbers
    Complex resultSubtract = subtractComplex(c1, c2);
    printf("Subtraction: ");
    printComplex(resultSubtract);
    printf("\n");

    // Multiply the two complex numbers
    Complex resultMultiply = multiplyComplex(c1, c2);
    printf("Multiplication: ");
    printComplex(resultMultiply);
    printf("\n");

    // Divide the two complex numbers
    Complex resultDivide = divideComplex(c1, c2);
    printf("Division: ");
    printComplex(resultDivide);
    printf("\n");

    // Calculate the absolute value of a complex number
    double absoluteValue = absoluteValueComplex(c1);
    printf("Absolute value: %f\n", absoluteValue);

    return 0;
}