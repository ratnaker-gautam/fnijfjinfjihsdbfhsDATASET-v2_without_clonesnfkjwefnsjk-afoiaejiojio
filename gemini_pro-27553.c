//GEMINI-pro DATASET v1.0 Category: Educational ; Style: complex
// Behold, the magnificent masterpiece of a C educational example program!
// Prepare to witness the splendor of complex and elegant code!

#include <stdio.h>
#include <stdlib.h>
#include <math.h>
#include <time.h>
#include <string.h>
#include <stdbool.h>

#define PI 3.14159265
#define EULER 2.71828182

// Define a custom data structure to hold a complex number.
typedef struct {
    double real;
    double imag;
} complex_number;

// Declare a function to add two complex numbers.
complex_number add_complex(complex_number a, complex_number b) {
    complex_number result;
    result.real = a.real + b.real;
    result.imag = a.imag + b.imag;
    return result;
}

// Declare a function to subtract two complex numbers.
complex_number subtract_complex(complex_number a, complex_number b) {
    complex_number result;
    result.real = a.real - b.real;
    result.imag = a.imag - b.imag;
    return result;
}

// Declare a function to multiply two complex numbers.
complex_number multiply_complex(complex_number a, complex_number b) {
    complex_number result;
    result.real = (a.real * b.real) - (a.imag * b.imag);
    result.imag = (a.real * b.imag) + (a.imag * b.real);
    return result;
}

// Declare a function to divide two complex numbers.
complex_number divide_complex(complex_number a, complex_number b) {
    complex_number result;
    double denominator = (b.real * b.real) + (b.imag * b.imag);
    result.real = ((a.real * b.real) + (a.imag * b.imag)) / denominator;
    result.imag = ((a.imag * b.real) - (a.real * b.imag)) / denominator;
    return result;
}

// Declare a function to calculate the absolute value of a complex number.
double absolute_complex(complex_number a) {
    return sqrt((a.real * a.real) + (a.imag * a.imag));
}

// Declare a function to calculate the argument of a complex number.
double argument_complex(complex_number a) {
    return atan2(a.imag, a.real);
}

// Declare a function to print a complex number in the form a + bi.
void print_complex(complex_number a) {
    printf("%f + %fi\n", a.real, a.imag);
}

// The main function.
int main() {
    // Seed the random number generator.
    srand(time(NULL));

    // Generate two random complex numbers.
    complex_number a;
    a.real = (double) rand() / RAND_MAX;
    a.imag = (double) rand() / RAND_MAX;

    complex_number b;
    b.real = (double) rand() / RAND_MAX;
    b.imag = (double) rand() / RAND_MAX;

    // Print the two complex numbers.
    printf("The first complex number is: ");
    print_complex(a);

    printf("The second complex number is: ");
    print_complex(b);

    // Perform the four basic arithmetic operations on the two complex numbers.
    complex_number sum = add_complex(a, b);
    complex_number difference = subtract_complex(a, b);
    complex_number product = multiply_complex(a, b);
    complex_number quotient = divide_complex(a, b);

    // Print the results of the four basic arithmetic operations.
    printf("The sum of the two complex numbers is: ");
    print_complex(sum);

    printf("The difference of the two complex numbers is: ");
    print_complex(difference);

    printf("The product of the two complex numbers is: ");
    print_complex(product);

    printf("The quotient of the two complex numbers is: ");
    print_complex(quotient);

    // Calculate the absolute value and argument of the first complex number.
    double absolute_value = absolute_complex(a);
    double argument = argument_complex(a);

    // Print the absolute value and argument of the first complex number.
    printf("The absolute value of the first complex number is: %f\n", absolute_value);
    printf("The argument of the first complex number is: %f\n", argument);

    return 0;
}