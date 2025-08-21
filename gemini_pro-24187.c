//GEMINI-pro DATASET v1.0 Category: Math exercise ; Style: scalable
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
    result.real = (a.real * b.real) - (a.imaginary * b.imaginary);
    result.imaginary = (a.real * b.imaginary) + (a.imaginary * b.real);
    return result;
}

// Define the function to divide two complex numbers
complex_number divide_complex_numbers(complex_number a, complex_number b) {
    complex_number result;
    double denominator = (b.real * b.real) + (b.imaginary * b.imaginary);
    result.real = ((a.real * b.real) + (a.imaginary * b.imaginary)) / denominator;
    result.imaginary = ((a.imaginary * b.real) - (a.real * b.imaginary)) / denominator;
    return result;
}

// Define the function to calculate the magnitude of a complex number
double magnitude_complex_number(complex_number a) {
    return sqrt((a.real * a.real) + (a.imaginary * a.imaginary));
}

// Define the function to calculate the argument of a complex number
double argument_complex_number(complex_number a) {
    return atan2(a.imaginary, a.real);
}

// Define the function to print a complex number
void print_complex_number(complex_number a) {
    printf("(%f, %f)\n", a.real, a.imaginary);
}

// Define the main function
int main() {
    // Create two complex numbers
    complex_number a = {3.0, 4.0};
    complex_number b = {5.0, 6.0};

    // Print the two complex numbers
    printf("The first complex number is: ");
    print_complex_number(a);

    printf("The second complex number is: ");
    print_complex_number(b);

    // Add the two complex numbers
    complex_number sum = add_complex_numbers(a, b);

    // Print the sum of the two complex numbers
    printf("The sum of the two complex numbers is: ");
    print_complex_number(sum);

    // Subtract the two complex numbers
    complex_number difference = subtract_complex_numbers(a, b);

    // Print the difference of the two complex numbers
    printf("The difference of the two complex numbers is: ");
    print_complex_number(difference);

    // Multiply the two complex numbers
    complex_number product = multiply_complex_numbers(a, b);

    // Print the product of the two complex numbers
    printf("The product of the two complex numbers is: ");
    print_complex_number(product);

    // Divide the two complex numbers
    complex_number quotient = divide_complex_numbers(a, b);

    // Print the quotient of the two complex numbers
    printf("The quotient of the two complex numbers is: ");
    print_complex_number(quotient);

    // Calculate the magnitude of the first complex number
    double magnitude = magnitude_complex_number(a);

    // Print the magnitude of the first complex number
    printf("The magnitude of the first complex number is: %f\n", magnitude);

    // Calculate the argument of the first complex number
    double argument = argument_complex_number(a);

    // Print the argument of the first complex number
    printf("The argument of the first complex number is: %f\n", argument);

    return 0;
}