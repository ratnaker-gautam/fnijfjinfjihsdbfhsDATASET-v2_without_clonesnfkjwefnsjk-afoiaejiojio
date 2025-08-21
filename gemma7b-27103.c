//Gemma-7B DATASET v1.0 Category: Math exercise ; Style: sophisticated
#include <stdio.h>
#include <stdlib.h>
#include <math.h>

int main() {
    // Define a complex number structure
    typedef struct Complex {
        int real;
        int img;
    } Complex;

    // Create a function to add two complex numbers
    Complex addComplex(Complex a, Complex b) {
        Complex c;
        c.real = a.real + b.real;
        c.img = a.img + b.img;
        return c;
    }

    // Create a function to subtract two complex numbers
    Complex subtractComplex(Complex a, Complex b) {
        Complex c;
        c.real = a.real - b.real;
        c.img = a.img - b.img;
        return c;
    }

    // Create a function to multiply two complex numbers
    Complex multiplyComplex(Complex a, Complex b) {
        Complex c;
        c.real = a.real * b.real - a.img * b.img;
        c.img = a.real * b.img + a.img * b.real;
        return c;
    }

    // Create a function to divide two complex numbers
    Complex divideComplex(Complex a, Complex b) {
        Complex c;
        c.real = (a.real * b.real + a.img * b.img) / (b.real * b.real + b.img * b.img);
        c.img = (a.img * b.real - a.real * b.img) / (b.real * b.real + b.img * b.img);
        return c;
    }

    // Get two complex numbers from the user
    Complex a;
    printf("Enter the real part of the first complex number: ");
    scanf("%d", &a.real);

    printf("Enter the imaginary part of the first complex number: ");
    scanf("%d", &a.img);

    Complex b;
    printf("Enter the real part of the second complex number: ");
    scanf("%d", &b.real);

    printf("Enter the imaginary part of the second complex number: ");
    scanf("%d", &b.img);

    // Add the two complex numbers
    Complex c = addComplex(a, b);

    // Subtract the two complex numbers
    Complex d = subtractComplex(a, b);

    // Multiply the two complex numbers
    Complex e = multiplyComplex(a, b);

    // Divide the two complex numbers
    Complex f = divideComplex(a, b);

    // Print the results
    printf("The sum of the two complex numbers is: %.2f + %.2fi\n", c.real, c.img);

    printf("The difference of the two complex numbers is: %.2f + %.2fi\n", d.real, d.img);

    printf("The product of the two complex numbers is: %.2f + %.2fi\n", e.real, e.img);

    printf("The quotient of the two complex numbers is: %.2f + %.2fi\n", f.real, f.img);

    return 0;
}