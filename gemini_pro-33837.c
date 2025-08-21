//GEMINI-pro DATASET v1.0 Category: Scientific Calculator Implementation ; Style: immersive
#include <stdio.h>
#include <stdlib.h>
#include <math.h>

typedef struct _complex {
    double real;
    double imag;
} complex;

complex add(complex a, complex b) {
    complex result;
    result.real = a.real + b.real;
    result.imag = a.imag + b.imag;
    return result;
}

complex subtract(complex a, complex b) {
    complex result;
    result.real = a.real - b.real;
    result.imag = a.imag - b.imag;
    return result;
}

complex multiply(complex a, complex b) {
    complex result;
    result.real = a.real * b.real - a.imag * b.imag;
    result.imag = a.real * b.imag + a.imag * b.real;
    return result;
}

complex divide(complex a, complex b) {
    complex result;
    double denominator = b.real * b.real + b.imag * b.imag;
    result.real = (a.real * b.real + a.imag * b.imag) / denominator;
    result.imag = (a.imag * b.real - a.real * b.imag) / denominator;
    return result;
}

complex power(complex a, double n) {
    complex result;
    double r = sqrt(a.real * a.real + a.imag * a.imag);
    double theta = atan2(a.imag, a.real);
    result.real = pow(r, n) * cos(n * theta);
    result.imag = pow(r, n) * sin(n * theta);
    return result;
}

complex exponential(complex a) {
    complex result;
    result.real = exp(a.real) * cos(a.imag);
    result.imag = exp(a.real) * sin(a.imag);
    return result;
}

complex logarithm(complex a) {
    complex result;
    result.real = log(sqrt(a.real * a.real + a.imag * a.imag));
    result.imag = atan2(a.imag, a.real);
    return result;
}

complex sine(complex a) {
    complex result;
    result.real = sin(a.real) * cosh(a.imag);
    result.imag = cos(a.real) * sinh(a.imag);
    return result;
}

complex cosine(complex a) {
    complex result;
    result.real = cos(a.real) * cosh(a.imag);
    result.imag = -sin(a.real) * sinh(a.imag);
    return result;
}

complex tangent(complex a) {
    complex result;
    result.real = sin(a.real) * cosh(a.imag) / (cos(a.real) * cosh(a.imag) + sin(a.real) * sinh(a.imag));
    result.imag = cos(a.real) * sinh(a.imag) / (cos(a.real) * cosh(a.imag) + sin(a.real) * sinh(a.imag));
    return result;
}

complex hyperbolic_sine(complex a) {
    complex result;
    result.real = sinh(a.real) * cos(a.imag);
    result.imag = cosh(a.real) * sin(a.imag);
    return result;
}

complex hyperbolic_cosine(complex a) {
    complex result;
    result.real = cosh(a.real) * cos(a.imag);
    result.imag = sinh(a.real) * sin(a.imag);
    return result;
}

complex hyperbolic_tangent(complex a) {
    complex result;
    result.real = sinh(a.real) * cos(a.imag) / (cosh(a.real) * cos(a.imag) + sinh(a.real) * sin(a.imag));
    result.imag = cosh(a.real) * sin(a.imag) / (cosh(a.real) * cos(a.imag) + sinh(a.real) * sin(a.imag));
    return result;
}

int main() {
    complex a, b;
    int choice;

    printf("Enter the real and imaginary parts of the first complex number:\n");
    scanf("%lf %lf", &a.real, &a.imag);

    printf("Enter the real and imaginary parts of the second complex number:\n");
    scanf("%lf %lf", &b.real, &b.imag);

    printf("1. Addition\n");
    printf("2. Subtraction\n");
    printf("3. Multiplication\n");
    printf("4. Division\n");
    printf("5. Power\n");
    printf("6. Exponential\n");
    printf("7. Logarithm\n");
    printf("8. Sine\n");
    printf("9. Cosine\n");
    printf("10. Tangent\n");
    printf("11. Hyperbolic Sine\n");
    printf("12. Hyperbolic Cosine\n");
    printf("13. Hyperbolic Tangent\n");

    printf("Enter your choice: ");
    scanf("%d", &choice);

    switch (choice) {
        case 1:
            printf("The result of the addition is: %lf + %lfi\n", add(a, b).real, add(a, b).imag);
            break;
        case 2:
            printf("The result of the subtraction is: %lf + %lfi\n", subtract(a, b).real, subtract(a, b).imag);
            break;
        case 3:
            printf("The result of the multiplication is: %lf + %lfi\n", multiply(a, b).real, multiply(a, b).imag);
            break;
        case 4:
            printf("The result of the division is: %lf + %lfi\n", divide(a, b).real, divide(a, b).imag);
            break;
        case 5:
            double n;
            printf("Enter the power: ");
            scanf("%lf", &n);
            printf("The result of the power is: %lf + %lfi\n", power(a, n).real, power(a, n).imag);
            break;
        case 6:
            printf("The result of the exponential is: %lf + %lfi\n", exponential(a).real, exponential(a).imag);
            break;
        case 7:
            printf("The result of the logarithm is: %lf + %lfi\n", logarithm(a).real, logarithm(a).imag);
            break;
        case 8:
            printf("The result of the sine is: %lf + %lfi\n", sine(a).real, sine(a).imag);
            break;
        case 9:
            printf("The result of the cosine is: %lf + %lfi\n", cosine(a).real, cosine(a).imag);
            break;
        case 10:
            printf("The result of the tangent is: %lf + %lfi\n", tangent(a).real, tangent(a).imag);
            break;
        case 11:
            printf("The result of the hyperbolic sine is: %lf + %lfi\n", hyperbolic_sine(a).real, hyperbolic_sine(a).imag);
            break;
        case 12:
            printf("The result of the hyperbolic cosine is: %lf + %lfi\n", hyperbolic_cosine(a).real, hyperbolic_cosine(a).imag);
            break;
        case 13:
            printf("The result of the hyperbolic tangent is: %lf + %lfi\n", hyperbolic_tangent(a).real, hyperbolic_tangent(a).imag);
            break;
        default:
            printf("Invalid choice!\n");
    }

    return 0;
}