//LLAMA2-13B DATASET v1.0 Category: Arithmetic ; Style: standalone
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

// Define a struct to represent a complex number
typedef struct {
    int real;
    int imag;
} complex;

// Define some functions to perform arithmetic operations
complex add(complex a, complex b) {
    return (complex) { a.real + b.real, a.imag + b.imag };
}

complex subtract(complex a, complex b) {
    return (complex) { a.real - b.real, a.imag - b.imag };
}

complex multiply(complex a, complex b) {
    return (complex) { a.real * b.real - a.imag * b.imag,
                        2 * a.real * b.imag + a.imag * b.real };
}

complex divide(complex a, complex b) {
    return (complex) { a.real / b.real, a.imag / b.imag };
}

// Define a main function to demonstrate the usage of the functions
int main() {
    srand(time(NULL));

    // Create two complex numbers randomly
    complex a = { rand() % 100, rand() % 100 };
    complex b = { rand() % 100, rand() % 100 };

    // Perform some arithmetic operations
    complex c = add(a, b);
    complex d = subtract(a, b);
    complex e = multiply(a, b);
    complex f = divide(a, b);

    // Print the results
    printf("a + b = %d + %di\n", c.real, c.imag);
    printf("a - b = %d - %d i\n", d.real, d.imag);
    printf("a * b = %d * %d + %d i\n", e.real, e.imag);
    printf("a / b = %d / %d\n", f.real, f.imag);

    return 0;
}