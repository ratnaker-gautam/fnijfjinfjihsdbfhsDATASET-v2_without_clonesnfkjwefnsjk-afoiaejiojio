//GEMINI-pro DATASET v1.0 Category: Math exercise ; Style: safe
#include <stdio.h>
#include <stdlib.h>
#include <stdbool.h>
#include <math.h>

int main() {
    // Define a struct to represent a complex number.
    typedef struct {
        double real;
        double imaginary;
    } Complex;

    // Create a function to add two complex numbers.
    Complex add_complex(Complex a, Complex b) {
        Complex result;
        result.real = a.real + b.real;
        result.imaginary = a.imaginary + b.imaginary;
        return result;
    }

    // Create a function to subtract two complex numbers.
    Complex subtract_complex(Complex a, Complex b) {
        Complex result;
        result.real = a.real - b.real;
        result.imaginary = a.imaginary - b.imaginary;
        return result;
    }

    // Create a function to multiply two complex numbers.
    Complex multiply_complex(Complex a, Complex b) {
        Complex result;
        result.real = a.real * b.real - a.imaginary * b.imaginary;
        result.imaginary = a.real * b.imaginary + a.imaginary * b.real;
        return result;
    }

    // Create a function to divide two complex numbers.
    Complex divide_complex(Complex a, Complex b) {
        Complex result;
        double denominator = b.real * b.real + b.imaginary * b.imaginary;
        result.real = (a.real * b.real + a.imaginary * b.imaginary) / denominator;
        result.imaginary = (a.imaginary * b.real - a.real * b.imaginary) / denominator;
        return result;
    }

    // Create a function to calculate the magnitude of a complex number.
    double magnitude_complex(Complex a) {
        return sqrt(a.real * a.real + a.imaginary * a.imaginary);
    }

    // Create a function to calculate the argument of a complex number.
    double argument_complex(Complex a) {
        return atan2(a.imaginary, a.real);
    }

    // Create a function to print a complex number.
    void print_complex(Complex a) {
        printf("(%f, %f)\n", a.real, a.imaginary);
    }

    // Test the complex number functions.
    Complex a = {1.0, 2.0};
    Complex b = {3.0, 4.0};
    Complex c;

    printf("a = ");
    print_complex(a);

    printf("b = ");
    print_complex(b);

    printf("a + b = ");
    c = add_complex(a, b);
    print_complex(c);

    printf("a - b = ");
    c = subtract_complex(a, b);
    print_complex(c);

    printf("a * b = ");
    c = multiply_complex(a, b);
    print_complex(c);

    printf("a / b = ");
    c = divide_complex(a, b);
    print_complex(c);

    printf("Magnitude of a = %f\n", magnitude_complex(a));
    printf("Argument of a = %f\n", argument_complex(a));

    return 0;
}