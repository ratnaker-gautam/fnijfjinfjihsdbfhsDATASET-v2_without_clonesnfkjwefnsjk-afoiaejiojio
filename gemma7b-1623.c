//Gemma-7B DATASET v1.0 Category: Scientific Calculator Implementation ; Style: ultraprecise
#include <stdio.h>
#include <stdlib.h>
#include <math.h>

#define MAX_BUFFER_SIZE 1024

typedef struct ComplexNumber
{
    double real;
    double imag;
} ComplexNumber;

ComplexNumber complex_number_add(ComplexNumber a, ComplexNumber b)
{
    ComplexNumber c;
    c.real = a.real + b.real;
    c.imag = a.imag + b.imag;
    return c;
}

ComplexNumber complex_number_subtract(ComplexNumber a, ComplexNumber b)
{
    ComplexNumber c;
    c.real = a.real - b.real;
    c.imag = a.imag - b.imag;
    return c;
}

ComplexNumber complex_number_multiply(ComplexNumber a, ComplexNumber b)
{
    ComplexNumber c;
    c.real = (a.real * b.real - a.imag * b.imag) / 2.0;
    c.imag = (a.real * b.imag + a.imag * b.real) / 2.0;
    return c;
}

ComplexNumber complex_number_divide(ComplexNumber a, ComplexNumber b)
{
    ComplexNumber c;
    c.real = (a.real * b.real + a.imag * b.imag) / (b.real * b.real + b.imag * b.imag);
    c.imag = (a.imag * b.real - a.real * b.imag) / (b.real * b.real + b.imag * b.imag);
    return c;
}

int main()
{
    ComplexNumber a;
    a.real = 5.0;
    a.imag = 3.0;

    ComplexNumber b;
    b.real = 2.0;
    b.imag = 4.0;

    ComplexNumber c;
    c = complex_number_add(a, b);

    ComplexNumber d;
    d = complex_number_subtract(a, b);

    ComplexNumber e;
    e = complex_number_multiply(a, b);

    ComplexNumber f;
    f = complex_number_divide(a, b);

    printf("The result of the addition is: %.2lf + %.2lf i\n", c.real, c.imag);
    printf("The result of the subtraction is: %.2lf + %.2lf i\n", d.real, d.imag);
    printf("The result of the multiplication is: %.2lf + %.2lf i\n", e.real, e.imag);
    printf("The result of the division is: %.2lf + %.2lf i\n", f.real, f.imag);

    return 0;
}