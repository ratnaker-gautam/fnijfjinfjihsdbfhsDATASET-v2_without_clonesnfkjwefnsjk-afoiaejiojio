//GPT-4o-mini DATASET v1.0 Category: Math exercise ; Style: complex
#include <stdio.h>
#include <stdlib.h>

typedef struct {
    double real;
    double imag;
} Complex;

Complex add(Complex a, Complex b) {
    Complex result;
    result.real = a.real + b.real;
    result.imag = a.imag + b.imag;
    return result;
}

Complex subtract(Complex a, Complex b) {
    Complex result;
    result.real = a.real - b.real;
    result.imag = a.imag - b.imag;
    return result;
}

Complex multiply(Complex a, Complex b) {
    Complex result;
    result.real = (a.real * b.real - a.imag * b.imag);
    result.imag = (a.real * b.imag + a.imag * b.real);
    return result;
}

Complex divide(Complex a, Complex b) {
    Complex result;
    double denominator = b.real * b.real + b.imag * b.imag;
    if (denominator == 0) {
        fprintf(stderr, "Division by zero error!\n");
        exit(EXIT_FAILURE);
    }
    result.real = (a.real * b.real + a.imag * b.imag) / denominator;
    result.imag = (a.imag * b.real - a.real * b.imag) / denominator;
    return result;
}

void printComplex(Complex c) {
    if (c.imag >= 0) {
        printf("Result: %.2f + %.2fi\n", c.real, c.imag);
    } else {
        printf("Result: %.2f - %.2fi\n", c.real, -c.imag);
    }
}

int main(int argc, char *argv[]) {
    Complex num1, num2, result;
    int choice;

    printf("Welcome to the Complex Number Calculator!\n");

    // Input for the first complex number
    printf("Enter real part of first complex number: ");
    scanf("%lf", &num1.real);
    printf("Enter imaginary part of first complex number: ");
    scanf("%lf", &num1.imag);

    // Input for the second complex number
    printf("Enter real part of second complex number: ");
    scanf("%lf", &num2.real);
    printf("Enter imaginary part of second complex number: ");
    scanf("%lf", &num2.imag);

    printf("Choose an operation:\n");
    printf("1. Addition\n");
    printf("2. Subtraction\n");
    printf("3. Multiplication\n");
    printf("4. Division\n");
    printf("Enter your choice (1-4): ");
    scanf("%d", &choice);

    switch (choice) {
        case 1:
            result = add(num1, num2);
            printComplex(result);
            break;
        case 2:
            result = subtract(num1, num2);
            printComplex(result);
            break;
        case 3:
            result = multiply(num1, num2);
            printComplex(result);
            break;
        case 4:
            result = divide(num1, num2);
            printComplex(result);
            break;
        default:
            fprintf(stderr, "Invalid choice! Please select a valid operation.\n");
            return EXIT_FAILURE;
    }

    // Additional feature - magnitude and angle calculation
    double magnitude1 = num1.real * num1.real + num1.imag * num1.imag;
    double magnitude2 = num2.real * num2.real + num2.imag * num2.imag;
    double angle1 = atan2(num1.imag, num1.real);
    double angle2 = atan2(num2.imag, num2.real);

    printf("\nMagnitude and Angles:\n");
    printf("Magnitude of first complex number: %.2f\n", sqrt(magnitude1));
    printf("Magnitude of second complex number: %.2f\n", sqrt(magnitude2));
    printf("Angle of first complex number (in radians): %.2f\n", angle1);
    printf("Angle of second complex number (in radians): %.2f\n", angle2);

    printf("\nThank you for using the Complex Number Calculator!\n");
    return EXIT_SUCCESS;
}