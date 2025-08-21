//Code Llama-13B DATASET v1.0 Category: Scientific Calculator Implementation ; Style: energetic
/*
 * Scientific Calculator
 *
 * This program allows the user to perform various scientific calculations
 * with numbers and functions.
 *
 * Author: [Your Name]
 * Date: [Today's Date]
 */

#include <stdio.h>
#include <stdlib.h>
#include <math.h>

// Define the functions
double add(double a, double b);
double subtract(double a, double b);
double multiply(double a, double b);
double divide(double a, double b);
double power(double a, double b);
double sqrt(double a);
double sin(double a);
double cos(double a);
double tan(double a);

// Define the main function
int main() {
    // Declare variables
    double num1, num2, result;
    char op;

    // Get the first number
    printf("Enter the first number: ");
    scanf("%lf", &num1);

    // Get the operator
    printf("Enter the operator (+, -, *, /, ^, sqrt, sin, cos, tan): ");
    scanf(" %c", &op);

    // Get the second number
    printf("Enter the second number: ");
    scanf("%lf", &num2);

    // Perform the operation
    switch (op) {
        case '+':
            result = add(num1, num2);
            break;
        case '-':
            result = subtract(num1, num2);
            break;
        case '*':
            result = multiply(num1, num2);
            break;
        case '/':
            result = divide(num1, num2);
            break;
        case '^':
            result = power(num1, num2);
            break;
        case 'sqrt':
            result = sqrt(num1);
            break;
        case 'sin':
            result = sin(num1);
            break;
        case 'cos':
            result = cos(num1);
            break;
        case 'tan':
            result = tan(num1);
            break;
        default:
            printf("Invalid operator\n");
            return 1;
    }

    // Print the result
    printf("Result: %f\n", result);

    return 0;
}

// Define the functions
double add(double a, double b) {
    return a + b;
}

double subtract(double a, double b) {
    return a - b;
}

double multiply(double a, double b) {
    return a * b;
}

double divide(double a, double b) {
    return a / b;
}

double power(double a, double b) {
    return pow(a, b);
}

double sqrt(double a) {
    return sqrt(a);
}

double sin(double a) {
    return sin(a);
}

double cos(double a) {
    return cos(a);
}

double tan(double a) {
    return tan(a);
}