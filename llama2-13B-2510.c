//LLAMA2-13B DATASET v1.0 Category: Math exercise ; Style: careful
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <math.h>

// Define a struct for a complex number
struct complex {
    int real;
    int imag;
};

// Define a function to convert a string to a complex number
struct complex string_to_complex(char *str) {
    // Parse the string into real and imag parts
    int real = atoi(strtok(str, " +"));
    int imag = atoi(strtok(NULL, " +"));

    // Create a struct for the complex number
    struct complex c;
    c.real = real;
    c.imag = imag;

    // Return the struct
    return c;
}

// Define a function to add two complex numbers
struct complex add_complex(struct complex a, struct complex b) {
    // Calculate the sum of the real and imaginary parts
    int real = a.real + b.real;
    int imag = a.imag + b.imag;

    // Create a struct for the result
    struct complex c;
    c.real = real;
    c.imag = imag;

    // Return the result
    return c;
}

// Define a function to multiply a complex number by a scalar
struct complex scalar_mult(struct complex a, int b) {
    // Multiply the real and imaginary parts by the scalar
    int real = a.real * b;
    int imag = a.imag * b;

    // Create a struct for the result
    struct complex c;
    c.real = real;
    c.imag = imag;

    // Return the result
    return c;
}

// Define a function to print a complex number in polar form
void print_polar(struct complex a) {
    // Calculate the magnitude and angle of the complex number
    int mag = sqrt(a.real * a.real + a.imag * a.imag);
    int angle = atan2(a.imag, a.real);

    // Print the result in polar form
    printf("(%.2f, %.2f)", mag * cos(angle), mag * sin(angle));
}

int main() {
    // Define some complex numbers
    struct complex a = {3, 4};
    struct complex b = {2, 1};
    struct complex c = {1, 0};

    // Call the functions to perform operations
    struct complex d = add_complex(a, b);
    struct complex e = scalar_mult(c, 2);

    // Print the results
    print_polar(d);
    print_polar(e);

    return 0;
}