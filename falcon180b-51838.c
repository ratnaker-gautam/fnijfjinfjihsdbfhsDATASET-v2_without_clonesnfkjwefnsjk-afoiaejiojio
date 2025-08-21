//Falcon-180B DATASET v1.0 Category: Arithmetic ; Style: intelligent
#include <stdio.h>
#include <stdlib.h>
#include <math.h>

// Define a structure to represent a complex number
struct Complex {
    double real;
    double imag;
};

// Function to add two complex numbers
struct Complex addComplex(struct Complex a, struct Complex b) {
    struct Complex result;
    result.real = a.real + b.real;
    result.imag = a.imag + b.imag;
    return result;
}

// Function to subtract two complex numbers
struct Complex subtractComplex(struct Complex a, struct Complex b) {
    struct Complex result;
    result.real = a.real - b.real;
    result.imag = a.imag - b.imag;
    return result;
}

// Function to multiply two complex numbers
struct Complex multiplyComplex(struct Complex a, struct Complex b) {
    struct Complex result;
    result.real = a.real * b.real - a.imag * b.imag;
    result.imag = a.real * b.imag + a.imag * b.real;
    return result;
}

// Function to divide two complex numbers
struct Complex divideComplex(struct Complex a, struct Complex b) {
    double denominator = pow(b.real, 2) + pow(b.imag, 2);
    struct Complex result;
    result.real = (a.real * b.real + a.imag * b.imag) / denominator;
    result.imag = (a.imag * b.real - a.real * b.imag) / denominator;
    return result;
}

// Function to print a complex number
void printComplex(struct Complex c) {
    if (c.imag >= 0) {
        printf("%.2lf + %.2lfi\n", c.real, c.imag);
    } else {
        printf("%.2lf - %.2lfi\n", c.real, -c.imag);
    }
}

int main() {
    struct Complex a, b, result;
    
    // Input two complex numbers
    printf("Enter the first complex number (in the format a+bi): ");
    scanf("%lf+%lfi", &a.real, &a.imag);
    printf("Enter the second complex number (in the format a+bi): ");
    scanf("%lf+%lfi", &b.real, &b.imag);
    
    // Perform arithmetic operations
    result = addComplex(a, b);
    printf("Addition: ");
    printComplex(result);
    
    result = subtractComplex(a, b);
    printf("Subtraction: ");
    printComplex(result);
    
    result = multiplyComplex(a, b);
    printf("Multiplication: ");
    printComplex(result);
    
    result = divideComplex(a, b);
    printf("Division: ");
    printComplex(result);
    
    return 0;
}