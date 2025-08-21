//Gemma-7B DATASET v1.0 Category: Classical Circuit Simulator ; Style: future-proof
#include <stdio.h>
#include <stdlib.h>
#include <math.h>

// Define a complex number data type
typedef struct Complex {
    double real;
    double imag;
} Complex;

// Define a function to add two complex numbers
Complex addComplex(Complex a, Complex b) {
    Complex c;
    c.real = a.real + b.real;
    c.imag = a.imag + b.imag;
    return c;
}

// Define a function to subtract two complex numbers
Complex subtractComplex(Complex a, Complex b) {
    Complex c;
    c.real = a.real - b.real;
    c.imag = a.imag - b.imag;
    return c;
}

// Define a function to multiply two complex numbers
Complex multiplyComplex(Complex a, Complex b) {
    Complex c;
    c.real = a.real * b.real - a.imag * b.imag;
    c.imag = a.real * b.imag + a.imag * b.real;
    return c;
}

// Define a function to divide two complex numbers
Complex divideComplex(Complex a, Complex b) {
    Complex c;
    c.real = (a.real * b.real + a.imag * b.imag) / (b.real * b.real + b.imag * b.imag);
    c.imag = (a.imag * b.real - a.real * b.imag) / (b.real * b.real + b.imag * b.imag);
    return c;
}

int main() {
    // Create two complex numbers
    Complex a;
    a.real = 5;
    a.imag = 3;

    Complex b;
    b.real = 2;
    b.imag = 1;

    // Add the two complex numbers
    Complex c = addComplex(a, b);

    // Subtract the two complex numbers
    Complex d = subtractComplex(a, b);

    // Multiply the two complex numbers
    Complex e = multiplyComplex(a, b);

    // Divide the two complex numbers
    Complex f = divideComplex(a, b);

    // Print the results
    printf("The sum of a and b is: %.2lf + %.2lfj\n", c.real, c.imag);
    printf("The difference of a and b is: %.2lf + %.2lfj\n", d.real, d.imag);
    printf("The product of a and b is: %.2lf + %.2lfj\n", e.real, e.imag);
    printf("The quotient of a and b is: %.2lf + %.2lfj\n", f.real, f.imag);

    return 0;
}