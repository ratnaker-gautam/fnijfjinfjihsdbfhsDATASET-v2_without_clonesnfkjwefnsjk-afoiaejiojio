//LLAMA2-13B DATASET v1.0 Category: Math exercise ; Style: rigorous
#include <stdio.h>
#include <stdlib.h>
#include <math.h>

// Define a complex number structure
typedef struct {
    double real;
    double imag;
} complex;

// Define a function to convert a real number to a complex number
complex real_to_complex(double real) {
    return (complex) {real, 0};
}

// Define a function to convert a complex number to a real number
double complex_to_real(complex c) {
    return c.real;
}

// Define a function to add two complex numbers
complex add_complex(complex a, complex b) {
    return (complex) {a.real + b.real, a.imag + b.imag};
}

// Define a function to subtract one complex number from another
complex sub_complex(complex a, complex b) {
    return (complex) {a.real - b.real, a.imag - b.imag};
}

// Define a function to multiply a complex number by a real number
complex mult_complex_by_real(complex c, double d) {
    return (complex) {c.real * d, c.imag * d};
}

// Define a function to multiply two complex numbers
complex mult_complex(complex a, complex b) {
    return (complex) {a.real * b.real - a.imag * b.imag,
                       2 * a.real * b.imag + 2 * a.imag * b.real};
}

// Define a function to divide a complex number by a non-zero complex number
complex div_complex(complex a, complex b) {
    if (b.real == 0 && b.imag == 0) {
        printf("Error: cannot divide by zero!\n");
        return (complex) {0, 0};
    }
    return (complex) {a.real / b.real, a.imag / b.imag};
}

// Define a function to find the magnitude of a complex number
double mag(complex c) {
    return sqrt(c.real * c.real + c.imag * c.imag);
}

// Define a function to find the angle of a complex number in radians
double ang(complex c) {
    return atan2(c.imag, c.real);
}

int main() {
    complex a = real_to_complex(3.0);
    complex b = real_to_complex(4.0);
    complex c = add_complex(a, b);
    complex d = sub_complex(a, b);
    complex e = mult_complex(a, b);
    complex f = mult_complex_by_real(a, 2.0);
    complex g = div_complex(a, b);
    printf("a + b = %f + %fi\n", c.real, c.imag);
    printf("a - b = %f - %fi\n", d.real, d.imag);
    printf("a * b = %f + %fi\n", e.real, e.imag);
    printf("a * 2 = %f + %fi\n", f.real, f.imag);
    printf("a / b = %f + %fi\n", g.real, g.imag);
    printf("|a| = %f\n", mag(a));
    printf("arg(a) = %f radians\n", ang(a));
    return 0;
}