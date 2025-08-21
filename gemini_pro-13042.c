//GEMINI-pro DATASET v1.0 Category: Math exercise ; Style: protected
#include <stdio.h>
#include <stdlib.h>
#include <math.h>
#include <assert.h>

// Define a protected type for a complex number.
typedef struct {
    double real;
    double imaginary;
} complex_number_t;

// Define a set of operations for complex numbers.
complex_number_t complex_number_add(complex_number_t a, complex_number_t b) {
    complex_number_t result;
    result.real = a.real + b.real;
    result.imaginary = a.imaginary + b.imaginary;
    return result;
}

complex_number_t complex_number_subtract(complex_number_t a, complex_number_t b) {
    complex_number_t result;
    result.real = a.real - b.real;
    result.imaginary = a.imaginary - b.imaginary;
    return result;
}

complex_number_t complex_number_multiply(complex_number_t a, complex_number_t b) {
    complex_number_t result;
    result.real = a.real * b.real - a.imaginary * b.imaginary;
    result.imaginary = a.real * b.imaginary + a.imaginary * b.real;
    return result;
}

complex_number_t complex_number_divide(complex_number_t a, complex_number_t b) {
    assert(b.real != 0.0);
    complex_number_t result;
    result.real = (a.real * b.real + a.imaginary * b.imaginary) / (b.real * b.real + b.imaginary * b.imaginary);
    result.imaginary = (a.imaginary * b.real - a.real * b.imaginary) / (b.real * b.real + b.imaginary * b.imaginary);
    return result;
}

// Define a function to print a complex number.
void complex_number_print(complex_number_t number) {
    printf("%f + %fi\n", number.real, number.imaginary);
}

// Define a main function to test the complex number operations.
int main() {
    // Create two complex numbers.
    complex_number_t a = {1.0, 2.0};
    complex_number_t b = {3.0, 4.0};

    // Print the two complex numbers.
    printf("a = ");
    complex_number_print(a);
    printf("b = ");
    complex_number_print(b);

    // Perform the four basic operations on the two complex numbers.
    complex_number_t sum = complex_number_add(a, b);
    complex_number_t difference = complex_number_subtract(a, b);
    complex_number_t product = complex_number_multiply(a, b);
    complex_number_t quotient = complex_number_divide(a, b);

    // Print the results of the four operations.
    printf("a + b = ");
    complex_number_print(sum);
    printf("a - b = ");
    complex_number_print(difference);
    printf("a * b = ");
    complex_number_print(product);
    printf("a / b = ");
    complex_number_print(quotient);

    return 0;
}