//GEMINI-pro DATASET v1.0 Category: Arithmetic ; Style: scalable
#include <stdio.h>
#include <stdlib.h>

// Define a macro for the size of the array
#define ARRAY_SIZE 10

// Define a structure to represent a complex number
typedef struct {
    double real;
    double imaginary;
} complex_number;

// Declare an array of complex numbers
complex_number complex_array[ARRAY_SIZE];

// Function to initialize the array of complex numbers
void initialize_array(void) {
    for (int i = 0; i < ARRAY_SIZE; i++) {
        complex_array[i].real = i;
        complex_array[i].imaginary = i + 1;
    }
}

// Function to print the array of complex numbers
void print_array(void) {
    for (int i = 0; i < ARRAY_SIZE; i++) {
        printf("(%f, %f)\n", complex_array[i].real, complex_array[i].imaginary);
    }
}

// Function to add two complex numbers
complex_number add_complex_numbers(complex_number a, complex_number b) {
    complex_number result;
    result.real = a.real + b.real;
    result.imaginary = a.imaginary + b.imaginary;
    return result;
}

// Function to subtract two complex numbers
complex_number subtract_complex_numbers(complex_number a, complex_number b) {
    complex_number result;
    result.real = a.real - b.real;
    result.imaginary = a.imaginary - b.imaginary;
    return result;
}

// Function to multiply two complex numbers
complex_number multiply_complex_numbers(complex_number a, complex_number b) {
    complex_number result;
    result.real = a.real * b.real - a.imaginary * b.imaginary;
    result.imaginary = a.real * b.imaginary + a.imaginary * b.real;
    return result;
}

// Function to divide two complex numbers
complex_number divide_complex_numbers(complex_number a, complex_number b) {
    complex_number result;
    double denominator = b.real * b.real + b.imaginary * b.imaginary;
    result.real = (a.real * b.real + a.imaginary * b.imaginary) / denominator;
    result.imaginary = (a.imaginary * b.real - a.real * b.imaginary) / denominator;
    return result;
}

int main(void) {
    // Initialize the array of complex numbers
    initialize_array();

    // Print the original array
    printf("Original array:\n");
    print_array();

    // Add two complex numbers
    complex_number a = complex_array[0];
    complex_number b = complex_array[1];
    complex_number result = add_complex_numbers(a, b);

    // Print the result
    printf("Result of adding (%f, %f) and (%f, %f): (%f, %f)\n",
        a.real, a.imaginary, b.real, b.imaginary, result.real, result.imaginary);

    // Subtract two complex numbers
    complex_number c = complex_array[2];
    complex_number d = complex_array[3];
    result = subtract_complex_numbers(c, d);

    // Print the result
    printf("Result of subtracting (%f, %f) and (%f, %f): (%f, %f)\n",
        c.real, c.imaginary, d.real, d.imaginary, result.real, result.imaginary);

    // Multiply two complex numbers
    complex_number e = complex_array[4];
    complex_number f = complex_array[5];
    result = multiply_complex_numbers(e, f);

    // Print the result
    printf("Result of multiplying (%f, %f) and (%f, %f): (%f, %f)\n",
        e.real, e.imaginary, f.real, f.imaginary, result.real, result.imaginary);

    // Divide two complex numbers
    complex_number g = complex_array[6];
    complex_number h = complex_array[7];
    result = divide_complex_numbers(g, h);

    // Print the result
    printf("Result of dividing (%f, %f) by (%f, %f): (%f, %f)\n",
        g.real, g.imaginary, h.real, h.imaginary, result.real, result.imaginary);

    return 0;
}