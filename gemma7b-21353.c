//Gemma-7B DATASET v1.0 Category: Math exercise ; Style: sophisticated
#include <stdio.h>
#include <stdlib.h>
#include <math.h>

int main()
{
    // Define a complex number structure
    typedef struct Complex
    {
        int real;
        int img;
    } Complex;

    // Create a function to add two complex numbers
    Complex addComplex(Complex a, Complex b)
    {
        Complex c;
        c.real = a.real + b.real;
        c.img = a.img + b.img;
        return c;
    }

    // Create a function to multiply two complex numbers
    Complex multiplyComplex(Complex a, Complex b)
    {
        Complex c;
        c.real = a.real * b.real - a.img * b.img;
        c.img = a.real * b.img + a.img * b.real;
        return c;
    }

    // Create a function to print a complex number
    void printComplex(Complex z)
    {
        printf("%d + %di*i", z.real, z.img);
    }

    // Example usage
    Complex a, b, c;
    a.real = 5;
    a.img = 3;
    b.real = 2;
    b.img = -1;

    c = addComplex(a, b);
    printComplex(c);

    c = multiplyComplex(a, b);
    printComplex(c);

    return 0;
}