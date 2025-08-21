//GPT-4o-mini DATASET v1.0 Category: Arithmetic ; Style: mind-bending
#include <stdio.h>
#include <stdlib.h>
#include <math.h>
#include <time.h>

#define PI 3.14159265358979323846

// Structure to represent a complex number
typedef struct {
    double real;
    double imag;
} Complex;

// Function to add two complex numbers
Complex addComplex(Complex a, Complex b) {
    Complex result;
    result.real = a.real + b.real;
    result.imag = a.imag + b.imag;
    return result;
}

// Function to subtract two complex numbers
Complex subtractComplex(Complex a, Complex b) {
    Complex result;
    result.real = a.real - b.real;
    result.imag = a.imag - b.imag;
    return result;
}

// Function to multiply two complex numbers
Complex multiplyComplex(Complex a, Complex b) {
    Complex result;
    result.real = a.real * b.real - a.imag * b.imag;
    result.imag = a.real * b.imag + a.imag * b.real;
    return result;
}

// Function to divide two complex numbers
Complex divideComplex(Complex a, Complex b) {
    Complex result;
    double denominator = b.real * b.real + b.imag * b.imag;
    result.real = (a.real * b.real + a.imag * b.imag) / denominator;
    result.imag = (a.imag * b.real - a.real * b.imag) / denominator;
    return result;
}

// Function to generate a random double within a given range
double randomDouble(double min, double max) {
    return min + (double)rand() / (RAND_MAX / (max - min));
}

// Function to calculate the sine of a complex number
Complex complexSine(Complex z) {
    Complex result;
    result.real = sin(z.real) * cosh(z.imag);
    result.imag = cos(z.real) * sinh(z.imag);
    return result;
}

// Function to print a complex number
void printComplex(Complex z) {
    if (z.imag >= 0)
        printf("%.2f + %.2fi\n", z.real, z.imag);
    else
        printf("%.2f - %.2fi\n", z.real, -z.imag);
}

// Main function where the magic begins
int main() {
    srand(time(0)); // Seed for random number generation

    // Randomly generate two complex numbers
    Complex num1 = {randomDouble(-10.0, 10.0), randomDouble(-10.0, 10.0)};
    Complex num2 = {randomDouble(-10.0, 10.0), randomDouble(-10.0, 10.0)};

    printf("Complex Number 1: ");
    printComplex(num1);
    printf("Complex Number 2: ");
    printComplex(num2);

    // Perform arithmetic operations on complex numbers
    Complex sum = addComplex(num1, num2);
    Complex difference = subtractComplex(num1, num2);
    Complex product = multiplyComplex(num1, num2);
    Complex quotient = divideComplex(num1, num2);

    // Print results
    printf("\nSum: ");
    printComplex(sum);
    
    printf("Difference: ");
    printComplex(difference);
    
    printf("Product: ");
    printComplex(product);
    
    printf("Quotient: ");
    printComplex(quotient);

    // Calculate and print sine of a complex number
    Complex sine_num1 = complexSine(num1);
    printf("\nSine of Complex Number 1: ");
    printComplex(sine_num1);
    
    Complex sine_num2 = complexSine(num2);
    printf("Sine of Complex Number 2: ");
    printComplex(sine_num2);

    // Final mystical touch: Displaying their magnitudes
    double magnitude1 = sqrt(num1.real * num1.real + num1.imag * num1.imag);
    double magnitude2 = sqrt(num2.real * num2.real + num2.imag * num2.imag);

    printf("\nMagnitude of Complex Number 1: %.2f", magnitude1);
    printf("\nMagnitude of Complex Number 2: %.2f\n", magnitude2);

    return 0;
}