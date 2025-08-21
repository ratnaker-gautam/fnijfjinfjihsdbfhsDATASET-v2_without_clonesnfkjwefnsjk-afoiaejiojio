//Falcon-180B DATASET v1.0 Category: Arithmetic ; Style: multivariable
#include <stdio.h>

// Function prototypes
double add(double a, double b);
double subtract(double a, double b);
double multiply(double a, double b);
double divide(double a, double b);
double power(double a, double b);

int main() {
    double num1, num2, result;
    char operator;

    // Get user input
    printf("Enter the first number: ");
    scanf("%lf", &num1);
    printf("Enter the second number: ");
    scanf("%lf", &num2);
    printf("Enter the arithmetic operator (+, -, *, /, ^): ");
    scanf(" %c", &operator);

    // Perform arithmetic operation
    switch (operator) {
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
        default:
            printf("Invalid operator entered.\n");
            return 0;
    }

    // Display result
    printf("Result: %.2lf\n", result);

    return 0;
}

// Function to add two numbers
double add(double a, double b) {
    return a + b;
}

// Function to subtract two numbers
double subtract(double a, double b) {
    return a - b;
}

// Function to multiply two numbers
double multiply(double a, double b) {
    return a * b;
}

// Function to divide two numbers
double divide(double a, double b) {
    if (b == 0) {
        printf("Error: Division by zero.\n");
        return 0;
    }
    return a / b;
}

// Function to raise a number to a power
double power(double a, double b) {
    return pow(a, b);
}