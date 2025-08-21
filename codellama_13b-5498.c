//Code Llama-13B DATASET v1.0 Category: Scientific Calculator Implementation ; Style: ultraprecise
/*
 * Scientific Calculator Implementation Example Program
 *
 * This program implements a simple scientific calculator using C programming language.
 * It supports basic arithmetic operations such as addition, subtraction, multiplication,
 * and division, as well as advanced operations such as squaring and square root.
 *
 * Author: [Your Name]
 * Date: [Current Date]
 */

#include <stdio.h>
#include <stdlib.h>
#include <math.h>

#define PI 3.14159265358979323846

// Function to perform basic arithmetic operations
double performArithmeticOperation(double num1, double num2, char operation) {
    double result = 0;
    switch (operation) {
        case '+':
            result = num1 + num2;
            break;
        case '-':
            result = num1 - num2;
            break;
        case '*':
            result = num1 * num2;
            break;
        case '/':
            result = num1 / num2;
            break;
        default:
            printf("Invalid operation\n");
            return 0;
    }
    return result;
}

// Function to perform advanced operations
double performAdvancedOperation(double num, char operation) {
    double result = 0;
    switch (operation) {
        case '^':
            result = pow(num, 2);
            break;
        case '√':
            result = sqrt(num);
            break;
        default:
            printf("Invalid operation\n");
            return 0;
    }
    return result;
}

// Function to convert degrees to radians
double degToRad(double degrees) {
    return (degrees * PI) / 180;
}

// Function to convert radians to degrees
double radToDeg(double radians) {
    return (radians * 180) / PI;
}

// Function to perform trigonometric functions
double performTrigonometricFunction(double degrees, char operation) {
    double result = 0;
    double radians = degToRad(degrees);
    switch (operation) {
        case 's':
            result = sin(radians);
            break;
        case 'c':
            result = cos(radians);
            break;
        case 't':
            result = tan(radians);
            break;
        default:
            printf("Invalid operation\n");
            return 0;
    }
    return result;
}

// Main function
int main() {
    // Variables
    double num1, num2;
    char operation, operation2;
    char trig_operation;
    double result;

    // Input
    printf("Enter two numbers: ");
    scanf("%lf %lf", &num1, &num2);
    printf("Enter an operation (+, -, *, /): ");
    scanf(" %c", &operation);
    printf("Enter another operation (^, √, s, c, t): ");
    scanf(" %c", &operation2);
    printf("Enter a trigonometric operation (s, c, t): ");
    scanf(" %c", &trig_operation);

    // Perform operations
    result = performArithmeticOperation(num1, num2, operation);
    result = performAdvancedOperation(result, operation2);
    result = performTrigonometricFunction(result, trig_operation);

    // Output
    printf("Result: %lf\n", result);

    return 0;
}