//GEMINI-pro DATASET v1.0 Category: Performance-Critical Component ; Style: cheerful
#include <stdio.h>
#include <stdlib.h>
#include <math.h>

// Define a struct for a complex number
typedef struct {
    double real;
    double imag;
} complex_t;

// Function to add two complex numbers
complex_t add_complex(complex_t a, complex_t b) {
    complex_t result;

    result.real = a.real + b.real;
    result.imag = a.imag + b.imag;

    return result;
}

// Function to subtract two complex numbers
complex_t subtract_complex(complex_t a, complex_t b) {
    complex_t result;

    result.real = a.real - b.real;
    result.imag = a.imag - b.imag;

    return result;
}

// Function to multiply two complex numbers
complex_t multiply_complex(complex_t a, complex_t b) {
    complex_t result;

    result.real = a.real * b.real - a.imag * b.imag;
    result.imag = a.real * b.imag + a.imag * b.real;

    return result;
}

// Function to divide two complex numbers
complex_t divide_complex(complex_t a, complex_t b) {
    complex_t result;
    double denominator;

    denominator = b.real * b.real + b.imag * b.imag;

    result.real = (a.real * b.real + a.imag * b.imag) / denominator;
    result.imag = (a.imag * b.real - a.real * b.imag) / denominator;

    return result;
}

// Function to print a complex number
void print_complex(complex_t z) {
    printf("%f + %fi", z.real, z.imag);
}

int main() {
    // Define two complex numbers
    complex_t a = {1.0, 2.0};
    complex_t b = {3.0, 4.0};

    // Add the complex numbers
    complex_t c = add_complex(a, b);
    
    // Show the world the results!
    printf("The sum of ");
    print_complex(a);
    printf(" and ");
    print_complex(b);
    printf(" is ");
    print_complex(c);
    printf("\n");

    // Subtract the complex numbers
    c = subtract_complex(a, b);
    printf("The difference of ");
    print_complex(a);
    printf(" and ");
    print_complex(b);
    printf(" is ");
    print_complex(c);
    printf("\n");

    // Multiply the complex numbers
    c = multiply_complex(a, b);
    printf("The product of ");
    print_complex(a);
    printf(" and ");
    print_complex(b);
    printf(" is ");
    print_complex(c);
    printf("\n");

    // Divide the complex numbers
    c = divide_complex(a, b);
    printf("The quotient of ");
    print_complex(a);
    printf(" and ");
    print_complex(b);
    printf(" is ");
    print_complex(c);
    printf("\n");

    return 0;
}