//GPT-4o-mini DATASET v1.0 Category: Math exercise ; Style: systematic
#include <stdio.h>
#include <math.h>

// Define a structure to hold complex numbers
typedef struct {
    double real;
    double imaginary;
} ComplexNumber;

// Function to add two complex numbers
ComplexNumber add(ComplexNumber a, ComplexNumber b) {
    ComplexNumber result;
    result.real = a.real + b.real;
    result.imaginary = a.imaginary + b.imaginary;
    return result;
}

// Function to subtract two complex numbers
ComplexNumber subtract(ComplexNumber a, ComplexNumber b) {
    ComplexNumber result;
    result.real = a.real - b.real;
    result.imaginary = a.imaginary - b.imaginary;
    return result;
}

// Function to multiply two complex numbers
ComplexNumber multiply(ComplexNumber a, ComplexNumber b) {
    ComplexNumber result;
    result.real = a.real * b.real - a.imaginary * b.imaginary;
    result.imaginary = a.real * b.imaginary + a.imaginary * b.real;
    return result;
}

// Function to divide two complex numbers
ComplexNumber divide(ComplexNumber a, ComplexNumber b) {
    ComplexNumber result;
    double denominator = b.real * b.real + b.imaginary * b.imaginary;
    result.real = (a.real * b.real + a.imaginary * b.imaginary) / denominator;
    result.imaginary = (a.imaginary * b.real - a.real * b.imaginary) / denominator;
    return result;
}

// Function to display a complex number
void displayComplexNumber(ComplexNumber c) {
    if (c.imaginary >= 0)
        printf("%.2f + %.2fi\n", c.real, c.imaginary);
    else
        printf("%.2f - %.2fi\n", c.real, -c.imaginary);
}

// Function to compute the magnitude of a complex number
double magnitude(ComplexNumber c) {
    return sqrt(c.real * c.real + c.imaginary * c.imaginary);
}

// Function to compute the angle (phase) of a complex number
double angle(ComplexNumber c) {
    return atan2(c.imaginary, c.real);
}

// Function to demonstrate various operations with complex numbers
void complexOperations() {
    ComplexNumber num1, num2, result;
    
    // Input first complex number
    printf("Enter the first complex number (real and imaginary parts): ");
    scanf("%lf %lf", &num1.real, &num1.imaginary);
    
    // Input second complex number
    printf("Enter the second complex number (real and imaginary parts): ");
    scanf("%lf %lf", &num2.real, &num2.imaginary);
    
    // Displaying the input complex numbers
    printf("\nFirst Complex Number: ");
    displayComplexNumber(num1);
    printf("Second Complex Number: ");
    displayComplexNumber(num2);
    
    // Performing operations
    printf("\nAdding the two complex numbers:\n");
    result = add(num1, num2);
    displayComplexNumber(result);
    
    printf("\nSubtracting the two complex numbers:\n");
    result = subtract(num1, num2);
    displayComplexNumber(result);
    
    printf("\nMultiplying the two complex numbers:\n");
    result = multiply(num1, num2);
    displayComplexNumber(result);
    
    printf("\nDividing the two complex numbers:\n");
    if (num2.real == 0 && num2.imaginary == 0) {
        printf("Error: Division by zero in complex numbers\n");
    } else {
        result = divide(num1, num2);
        displayComplexNumber(result);
    }
    
    // Magnitude and angle of the first complex number
    printf("\nMagnitude of the first complex number: %.2f\n", magnitude(num1));
    printf("Angle (Phase) of the first complex number: %.2f radians\n", angle(num1));
    
    // Magnitude and angle of the second complex number
    printf("\nMagnitude of the second complex number: %.2f\n", magnitude(num2));
    printf("Angle (Phase) of the second complex number: %.2f radians\n", angle(num2));
}

// Main function
int main() {
    printf("Complex Number Operations Program\n");
    complexOperations();
    return 0;
}