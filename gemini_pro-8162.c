//GEMINI-pro DATASET v1.0 Category: Performance-Critical Component ; Style: careful
#include <stdio.h>
#include <stdlib.h>
#include <math.h>

// Define the structure of a complex number
typedef struct {
    double real;
    double imaginary;
} complex_number;

// Define the function to add two complex numbers
complex_number add_complex_numbers(complex_number a, complex_number b) {
    complex_number result;
    result.real = a.real + b.real;
    result.imaginary = a.imaginary + b.imaginary;
    return result;
}

// Define the function to subtract two complex numbers
complex_number subtract_complex_numbers(complex_number a, complex_number b) {
    complex_number result;
    result.real = a.real - b.real;
    result.imaginary = a.imaginary - b.imaginary;
    return result;
}

// Define the function to multiply two complex numbers
complex_number multiply_complex_numbers(complex_number a, complex_number b) {
    complex_number result;
    result.real = a.real * b.real - a.imaginary * b.imaginary;
    result.imaginary = a.real * b.imaginary + a.imaginary * b.real;
    return result;
}

// Define the function to divide two complex numbers
complex_number divide_complex_numbers(complex_number a, complex_number b) {
    complex_number result;
    double denominator = b.real * b.real + b.imaginary * b.imaginary;
    result.real = (a.real * b.real + a.imaginary * b.imaginary) / denominator;
    result.imaginary = (a.imaginary * b.real - a.real * b.imaginary) / denominator;
    return result;
}

// Define the function to calculate the magnitude of a complex number
double magnitude_complex_number(complex_number a) {
    return sqrt(a.real * a.real + a.imaginary * a.imaginary);
}

// Define the function to calculate the argument of a complex number
double argument_complex_number(complex_number a) {
    return atan2(a.imaginary, a.real);
}

// Define the function to print a complex number
void print_complex_number(complex_number a) {
    printf("%f + %fi\n", a.real, a.imaginary);
}

// Define the main function
int main() {
    // Define two complex numbers
    complex_number a = {1.0, 2.0};
    complex_number b = {3.0, 4.0};

    // Add the two complex numbers
    complex_number c = add_complex_numbers(a, b);

    // Subtract the two complex numbers
    complex_number d = subtract_complex_numbers(a, b);

    // Multiply the two complex numbers
    complex_number e = multiply_complex_numbers(a, b);

    // Divide the two complex numbers
    complex_number f = divide_complex_numbers(a, b);

    // Calculate the magnitude of the two complex numbers
    double magnitude_a = magnitude_complex_number(a);
    double magnitude_b = magnitude_complex_number(b);

    // Calculate the argument of the two complex numbers
    double argument_a = argument_complex_number(a);
    double argument_b = argument_complex_number(b);

    // Print the two complex numbers
    print_complex_number(c);
    print_complex_number(d);
    print_complex_number(e);
    print_complex_number(f);

    // Print the magnitude of the two complex numbers
    printf("Magnitude of a: %f\n", magnitude_a);
    printf("Magnitude of b: %f\n", magnitude_b);

    // Print the argument of the two complex numbers
    printf("Argument of a: %f\n", argument_a);
    printf("Argument of b: %f\n", argument_b);

    return 0;
}