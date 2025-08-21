//GEMINI-pro DATASET v1.0 Category: Scientific Calculator Implementation ; Style: grateful
#include <stdio.h>
#include <stdlib.h>
#include <math.h>

// Function to print the gratitude message
void print_gratitude() {
    printf("Thank you for using this calculator! I am grateful for the opportunity to serve you.\n\n");
}

// Function to perform basic arithmetic operations
double basic_arithmetic(double num1, double num2, char operator) {
    switch (operator) {
        case '+':
            return num1 + num2;
        case '-':
            return num1 - num2;
        case '*':
            return num1 * num2;
        case '/':
            if (num2 == 0) {
                printf("Error: Division by zero is undefined.\n");
                return NAN;
            }
            return num1 / num2;
        default:
            printf("Error: Invalid operator.\n");
            return NAN;
    }
}

// Function to perform advanced mathematical operations
double advanced_math(double num, char operator) {
    switch (operator) {
        case 's':
            return sin(num);
        case 'c':
            return cos(num);
        case 't':
            return tan(num);
        case 'l':
            return log(num);
        case 'e':
            return exp(num);
        default:
            printf("Error: Invalid operator.\n");
            return NAN;
    }
}

// Main function
int main() {
    // Print the gratitude message
    print_gratitude();

    // Get the user's input
    double num1, num2;
    char operator;
    printf("Enter the first number: ");
    scanf(" %lf", &num1);
    printf("Enter the operator (+, -, *, /): ");
    scanf(" %c", &operator);
    printf("Enter the second number: ");
    scanf(" %lf", &num2);

    // Perform the calculation
    double result;
    if (operator == '+' || operator == '-' || operator == '*' || operator == '/') {
        result = basic_arithmetic(num1, num2, operator);
    } else {
        result = advanced_math(num1, operator);
    }

    // Print the result
    if (!isnan(result)) {
        printf("The result is: %lf\n", result);
    }

    return 0;
}