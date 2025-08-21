//GEMINI-pro DATASET v1.0 Category: Educational ; Style: mathematical
#include <stdio.h>
#include <math.h>

// Define the complex number structure.
typedef struct complex {
    double real;
    double imag;
} complex;

// Define the function to add two complex numbers.
complex add(complex a, complex b) {
    complex c;
    c.real = a.real + b.real;
    c.imag = a.imag + b.imag;
    return c;
}

// Define the function to subtract two complex numbers.
complex subtract(complex a, complex b) {
    complex c;
    c.real = a.real - b.real;
    c.imag = a.imag - b.imag;
    return c;
}

// Define the function to multiply two complex numbers.
complex multiply(complex a, complex b) {
    complex c;
    c.real = a.real * b.real - a.imag * b.imag;
    c.imag = a.real * b.imag + a.imag * b.real;
    return c;
}

// Define the function to divide two complex numbers.
complex divide(complex a, complex b) {
    complex c;
    c.real = (a.real * b.real + a.imag * b.imag) / (b.real * b.real + b.imag * b.imag);
    c.imag = (a.imag * b.real - a.real * b.imag) / (b.real * b.real + b.imag * b.imag);
    return c;
}

// Define the function to calculate the absolute value of a complex number.
double abs(complex a) {
    return sqrt(a.real * a.real + a.imag * a.imag);
}

// Define the function to calculate the argument of a complex number.
double arg(complex a) {
    return atan2(a.imag, a.real);
}

// Define the function to print a complex number.
void print(complex a) {
    printf("(%f, %f)\n", a.real, a.imag);
}

int main() {
    // Create two complex numbers.
    complex a = {1.0, 2.0};
    complex b = {3.0, 4.0};

    // Print the two complex numbers.
    printf("a = ");
    print(a);
    printf("b = ");
    print(b);

    // Add the two complex numbers.
    complex c = add(a, b);

    // Print the sum of the two complex numbers.
    printf("a + b = ");
    print(c);

    // Subtract the two complex numbers.
    c = subtract(a, b);

    // Print the difference of the two complex numbers.
    printf("a - b = ");
    print(c);

    // Multiply the two complex numbers.
    c = multiply(a, b);

    // Print the product of the two complex numbers.
    printf("a * b = ");
    print(c);

    // Divide the two complex numbers.
    c = divide(a, b);

    // Print the quotient of the two complex numbers.
    printf("a / b = ");
    print(c);

    // Calculate the absolute value of the first complex number.
    double abs_a = abs(a);

    // Print the absolute value of the first complex number.
    printf("|a| = %f\n", abs_a);

    // Calculate the argument of the first complex number.
    double arg_a = arg(a);

    // Print the argument of the first complex number.
    printf("arg(a) = %f\n", arg_a);

    return 0;
}