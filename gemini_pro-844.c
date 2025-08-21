//GEMINI-pro DATASET v1.0 Category: Arithmetic ; Style: futuristic
#include <stdio.h>
#include <stdlib.h>
#include <stdbool.h>

// Define a futuristic data type for storing complex numbers
typedef struct {
    float real;
    float imaginary;
} complex_t;

// Define a futuristic function for adding two complex numbers
complex_t complex_add(complex_t a, complex_t b) {
    complex_t result;

    result.real = a.real + b.real;
    result.imaginary = a.imaginary + b.imaginary;

    return result;
}

// Define a futuristic function for multiplying two complex numbers
complex_t complex_multiply(complex_t a, complex_t b) {
    complex_t result;

    result.real = a.real * b.real - a.imaginary * b.imaginary;
    result.imaginary = a.real * b.imaginary + a.imaginary * b.real;

    return result;
}

// Define a futuristic function for printing a complex number
void complex_print(complex_t c) {
    printf("(%.2f, %.2f)", c.real, c.imaginary);
}

// Define a futuristic main function that uses the above functions
int main() {
    // Create two complex numbers
    complex_t a = {1.0, 2.0};
    complex_t b = {3.0, 4.0};

    // Add the two complex numbers
    complex_t c = complex_add(a, b);

    // Multiply the two complex numbers
    complex_t d = complex_multiply(a, b);

    // Print the results
    printf("The sum of ");
    complex_print(a);
    printf(" and ");
    complex_print(b);
    printf(" is ");
    complex_print(c);
    printf("\n");

    printf("The product of ");
    complex_print(a);
    printf(" and ");
    complex_print(b);
    printf(" is ");
    complex_print(d);
    printf("\n");

    return 0;
}