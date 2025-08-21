//MISTRAL-7B DATASET v1.0 Category: Math exercise ; Style: calm
#include <stdio.h>
#include <complex.h>

typedef struct {
    double real;
    double imag;
} Complex;

void printComplex(Complex z) {
    printf("(%lf, %lf)\n", z.real, z.imag);
}

Complex addComplex(Complex a, Complex b) {
    Complex sum;
    sum.real = a.real + b.real;
    sum.imag = a.imag + b.imag;
    return sum;
}

Complex subComplex(Complex a, Complex b) {
    Complex diff;
    diff.real = a.real - b.real;
    diff.imag = a.imag - b.imag;
    return diff;
}

Complex mulComplex(Complex a, Complex b) {
    Complex prod;
    prod.real = a.real * b.real - a.imag * b.imag;
    prod.imag = a.real * b.imag + a.imag * b.real;
    return prod;
}

Complex inputComplex() {
    Complex num;
    printf("Enter the real part: ");
    scanf("%lf", &num.real);
    printf("Enter the imaginary part: ");
    scanf("%lf", &num.imag);
    return num;
}

int main() {
    Complex num1, num2, result;

    printf("Welcome to Complex Calculator!\n");

    num1 = inputComplex();
    printf("You entered: ");
    printComplex(num1);

    num2 = inputComplex();
    printf("You entered: ");
    printComplex(num2);

    printf("Addition:\n");
    result = addComplex(num1, num2);
    printComplex(result);

    printf("Subtraction:\n");
    result = subComplex(num1, num2);
    printComplex(result);

    printf("Multiplication:\n");
    result = mulComplex(num1, num2);
    printComplex(result);

    return 0;
}