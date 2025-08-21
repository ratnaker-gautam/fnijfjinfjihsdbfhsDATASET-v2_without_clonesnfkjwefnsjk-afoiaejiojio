//Code Llama-13B DATASET v1.0 Category: Scientific Calculator Implementation ; Style: active
/*
 * Scientific Calculator Implementation in C
 */

#include <stdio.h>
#include <stdlib.h>
#include <math.h>

#define PI 3.14159

// Function to perform mathematical operations
double performOperation(char operation, double num1, double num2) {
    switch (operation) {
        case '+':
            return num1 + num2;
        case '-':
            return num1 - num2;
        case '*':
            return num1 * num2;
        case '/':
            return num1 / num2;
        case '^':
            return pow(num1, num2);
        case '%':
            return fmod(num1, num2);
        default:
            return 0;
    }
}

// Function to perform trigonometric operations
double performTrigonometricOperation(char operation, double angle) {
    switch (operation) {
        case 's':
            return sin(angle);
        case 'c':
            return cos(angle);
        case 't':
            return tan(angle);
        default:
            return 0;
    }
}

// Function to perform exponential operations
double performExponentialOperation(char operation, double num) {
    switch (operation) {
        case 'e':
            return exp(num);
        case 'E':
            return exp(num);
        case 'l':
            return log(num);
        case 'L':
            return log10(num);
        default:
            return 0;
    }
}

// Function to perform conversion operations
double performConversion(char operation, double num) {
    switch (operation) {
        case 'f':
            return (double)num;
        case 'd':
            return (double)num;
        case 'i':
            return (int)num;
        default:
            return 0;
    }
}

// Main function to perform calculations
int main() {
    char operation;
    double num1, num2, result;

    printf("Enter an operation (+, -, *, /, ^, %): ");
    scanf("%c", &operation);

    printf("Enter the first number: ");
    scanf("%lf", &num1);

    printf("Enter the second number: ");
    scanf("%lf", &num2);

    result = performOperation(operation, num1, num2);

    printf("Result: %lf\n", result);

    return 0;
}