//GEMINI-pro DATASET v1.0 Category: Digital signal processing ; Style: inquisitive
#include <stdio.h>
#include <stdlib.h>
#include <math.h>

// Define the complex data type
typedef struct {
    double real;
    double imag;
} complex;

// Function to add two complex numbers
complex add_complex(complex a, complex b) {
    complex c;
    c.real = a.real + b.real;
    c.imag = a.imag + b.imag;
    return c;
}

// Function to subtract two complex numbers
complex subtract_complex(complex a, complex b) {
    complex c;
    c.real = a.real - b.real;
    c.imag = a.imag - b.imag;
    return c;
}

// Function to multiply two complex numbers
complex multiply_complex(complex a, complex b) {
    complex c;
    c.real = a.real * b.real - a.imag * b.imag;
    c.imag = a.real * b.imag + a.imag * b.real;
    return c;
}

// Function to divide two complex numbers
complex divide_complex(complex a, complex b) {
    complex c;
    double denom = b.real * b.real + b.imag * b.imag;
    c.real = (a.real * b.real + a.imag * b.imag) / denom;
    c.imag = (a.imag * b.real - a.real * b.imag) / denom;
    return c;
}

// Function to calculate the magnitude of a complex number
double magnitude_complex(complex a) {
    return sqrt(a.real * a.real + a.imag * a.imag);
}

// Function to calculate the phase of a complex number
double phase_complex(complex a) {
    return atan2(a.imag, a.real);
}

// Function to print a complex number
void print_complex(complex a) {
    printf("(%f, %f)\n", a.real, a.imag);
}

int main() {
    // Create two complex numbers
    complex a = {1.0, 2.0};
    complex b = {3.0, 4.0};

    // Add the two complex numbers
    complex c = add_complex(a, b);

    // Subtract the two complex numbers
    complex d = subtract_complex(a, b);

    // Multiply the two complex numbers
    complex e = multiply_complex(a, b);

    // Divide the two complex numbers
    complex f = divide_complex(a, b);

    // Calculate the magnitude of the complex number c
    double mag_c = magnitude_complex(c);

    // Calculate the phase of the complex number c
    double phase_c = phase_complex(c);

    // Print the results
    printf("The sum of the two complex numbers is: ");
    print_complex(c);

    printf("The difference of the two complex numbers is: ");
    print_complex(d);

    printf("The product of the two complex numbers is: ");
    print_complex(e);

    printf("The quotient of the two complex numbers is: ");
    print_complex(f);

    printf("The magnitude of the complex number c is: %f\n", mag_c);

    printf("The phase of the complex number c is: %f\n", phase_c);

    return 0;
}