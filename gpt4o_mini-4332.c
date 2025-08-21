//GPT-4o-mini DATASET v1.0 Category: Scientific Calculator Implementation ; Style: surprised
#include <stdio.h>
#include <stdlib.h>
#include <math.h>

#define MAX_EXPRESSION_LENGTH 100

// Function prototypes
void displayMenu();
double add(double a, double b);
double subtract(double a, double b);
double multiply(double a, double b);
double divide(double a, double b);
double power(double base, double exponent);
double square_root(double value);
double evaluateExpression(char operation, double a, double b);

int main() {
    double num1, num2, result;
    char operation, buffer[MAX_EXPRESSION_LENGTH];

    printf("Welcome to the Ultimate Surprise Scientific Calculator!\n");
    displayMenu();

    while (1) {
        printf("Please enter your operation (or type 'exit' to quit): ");
        
        // Clear input buffer
        fgets(buffer, MAX_EXPRESSION_LENGTH, stdin);
        
        // Check for exit command
        if (strncmp(buffer, "exit", 4) == 0) {
            printf("Goodbye! Thank you for using the calculator!\n");
            break;
        }

        // Get the first number
        printf("Enter first number: ");
        scanf("%lf", &num1);
        getchar(); // Consume the newline character after the number entry

        // Get the operation
        printf("Enter operation (+, -, *, /, ^, r): ");
        scanf(" %c", &operation);
        getchar(); // Consume the newline character after the operation entry

        // Handle special case for square root
        if (operation == 'r') {
            result = square_root(num1);
            printf("The square root of %.2lf is %.2lf\n", num1, result);
            continue;
        }

        // Get the second number only if the operation is not square root
        printf("Enter second number: ");
        scanf("%lf", &num2);
        getchar(); // Consume the newline character after the number entry

        // Evaluate expression based on the selected operation
        result = evaluateExpression(operation, num1, num2);
        
        // Display result
        printf("Result: %.2lf\n", result);
    }

    return 0;
}

// Function to display the menu
void displayMenu() {
    printf("\n=======================\n");
    printf("Available Operations:\n");
    printf("1. Addition: +\n");
    printf("2. Subtraction: -\n");
    printf("3. Multiplication: *\n");
    printf("4. Division: /\n");
    printf("5. Power: ^ (exponentiation)\n");
    printf("6. Square Root: r (of only one number)\n");
    printf("=======================\n");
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
        printf("Error! Division by zero.\n");
        return NAN; // Return NaN for divide by zero
    }
    return a / b;
}

// Function to raise a number to a power
double power(double base, double exponent) {
    return pow(base, exponent);
}

// Function to calculate the square root of a number
double square_root(double value) {
    if (value < 0) {
        printf("Error! Square root of negative number.\n");
        return NAN; // Return NaN for negative numbers
    }
    return sqrt(value);
}

// Function to evaluate the expression based on the operation
double evaluateExpression(char operation, double a, double b) {
    switch (operation) {
        case '+': return add(a, b);
        case '-': return subtract(a, b);
        case '*': return multiply(a, b);
        case '/': return divide(a, b);
        case '^': return power(a, b);
        default:
            printf("Invalid operation.\n");
            return NAN; // Return NaN for invalid operations
    }
}