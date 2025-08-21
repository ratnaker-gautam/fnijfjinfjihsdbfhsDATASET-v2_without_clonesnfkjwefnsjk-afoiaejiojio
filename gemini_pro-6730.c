//GEMINI-pro DATASET v1.0 Category: Arithmetic ; Style: expert-level
#include <stdio.h>
#include <stdlib.h>
#include <math.h>

// A custom data type to represent complex numbers
typedef struct {
    double real;
    double imag;
} complex_number;

// Function to add two complex numbers
complex_number add_complex(complex_number a, complex_number b) {
    complex_number result;
    result.real = a.real + b.real;
    result.imag = a.imag + b.imag;
    return result;
}

// Function to subtract two complex numbers
complex_number subtract_complex(complex_number a, complex_number b) {
    complex_number result;
    result.real = a.real - b.real;
    result.imag = a.imag - b.imag;
    return result;
}

// Function to multiply two complex numbers
complex_number multiply_complex(complex_number a, complex_number b) {
    complex_number result;
    result.real = a.real * b.real - a.imag * b.imag;
    result.imag = a.real * b.imag + a.imag * b.real;
    return result;
}

// Function to divide two complex numbers
complex_number divide_complex(complex_number a, complex_number b) {
    complex_number result;
    double denominator = b.real * b.real + b.imag * b.imag;
    result.real = (a.real * b.real + a.imag * b.imag) / denominator;
    result.imag = (a.imag * b.real - a.real * b.imag) / denominator;
    return result;
}

// Function to calculate the absolute value of a complex number
double absolute_value_complex(complex_number a) {
    return sqrt(a.real * a.real + a.imag * a.imag);
}

// Function to calculate the argument of a complex number
double argument_complex(complex_number a) {
    return atan2(a.imag, a.real);
}

// Function to print a complex number in the form a + bi
void print_complex(complex_number a) {
    printf("%f + %fi", a.real, a.imag);
}

// Main function
int main() {
    // Declare two complex numbers
    complex_number a, b;

    // Get the input for the first complex number
    printf("Enter the real part of the first complex number: ");
    scanf("%lf", &a.real);
    printf("Enter the imaginary part of the first complex number: ");
    scanf("%lf", &a.imag);

    // Get the input for the second complex number
    printf("Enter the real part of the second complex number: ");
    scanf("%lf", &b.real);
    printf("Enter the imaginary part of the second complex number: ");
    scanf("%lf", &b.imag);

    // Print the original complex numbers
    printf("First complex number: ");
    print_complex(a);
    printf("\n");
    printf("Second complex number: ");
    print_complex(b);
    printf("\n\n");

    // Perform the arithmetic operations
    complex_number sum = add_complex(a, b);
    complex_number difference = subtract_complex(a, b);
    complex_number product = multiply_complex(a, b);
    complex_number quotient = divide_complex(a, b);

    // Print the results
    printf("Sum: ");
    print_complex(sum);
    printf("\n");
    printf("Difference: ");
    print_complex(difference);
    printf("\n");
    printf("Product: ");
    print_complex(product);
    printf("\n");
    printf("Quotient: ");
    print_complex(quotient);
    printf("\n");
    printf("Absolute value of the first complex number: %f\n", absolute_value_complex(a));
    printf("Argument of the first complex number: %f\n", argument_complex(a));

    return 0;
}