//MISTRAL-7B DATASET v1.0 Category: Arithmetic ; Style: calm
#include <stdio.h>
#include <stdlib.h>
#include <math.h>
#include <string.h>

typedef struct Complex {
    double real;
    double imag;
} Complex;

void printComplex(Complex c) {
    printf("(%lf, %lf)", c.real, c.imag);
}

Complex addComplex(Complex a, Complex b) {
    Complex result;

    result.real = a.real + b.real;
    result.imag = a.imag + b.imag;

    return result;
}

Complex subComplex(Complex a, Complex b) {
    Complex result;

    result.real = a.real - b.real;
    result.imag = a.imag - b.imag;

    return result;
}

Complex mulComplex(Complex a, Complex b) {
    Complex result;
    double realPart, imagPart;

    realPart = (a.real * b.real) - (a.imag * b.imag);
    imagPart = (a.real * b.imag) + (a.imag * b.real);

    result.real = realPart;
    result.imag = imagPart;

    return result;
}

Complex divComplex(Complex a, Complex b) {
    Complex result;
    double denominator = pow(b.real, 2) + pow(b.imag, 2);

    result.real = ((a.real * b.real) + (a.imag * b.imag)) / denominator;
    result.imag = ((a.imag * b.real) - (a.real * b.imag)) / denominator;

    return result;
}

Complex inputComplex() {
    Complex num;
    char temp[100];

    printf("Enter the complex number in the format 'a+bi': ");
    scanf("%s", temp);

    sscanf(temp, "%lf%c%lf%c", &num.real, &temp[0], &num.imag, &temp[2]);

    return num;
}

int main() {
    Complex a, b, c, d;
    char op;

    printf("Enter the first complex number: ");
    a = inputComplex();

    printf("Enter an operator (+, -, *, /): ");
    scanf(" %c", &op);

    printf("Enter the second complex number: ");
    b = inputComplex();

    switch (op) {
        case '+':
            c = addComplex(a, b);
            break;
        case '-':
            c = subComplex(a, b);
            break;
        case '*':
            c = mulComplex(a, b);
            break;
        case '/':
            c = divComplex(a, b);
            break;
        default:
            printf("Invalid operator!");
            return 1;
    }

    printf("The result is: ");
    printComplex(c);

    return 0;
}