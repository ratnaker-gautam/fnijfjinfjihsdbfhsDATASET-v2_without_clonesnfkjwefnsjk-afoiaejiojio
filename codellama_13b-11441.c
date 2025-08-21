//Code Llama-13B DATASET v1.0 Category: Scientific Calculator Implementation ; Style: beginner-friendly
/*
 * Scientific Calculator Implementation in C
 * Author: [Your Name]
 */

#include <stdio.h>
#include <math.h>

// Function to perform arithmetic operations
int perform_operation(char operation, float num1, float num2) {
    switch (operation) {
        case '+':
            return num1 + num2;
        case '-':
            return num1 - num2;
        case '*':
            return num1 * num2;
        case '/':
            return num1 / num2;
        case '%':
            return fmod(num1, num2);
        case '^':
            return pow(num1, num2);
        default:
            return 0;
    }
}

// Function to perform trigonometric operations
float perform_trigonometric_operation(char operation, float num) {
    switch (operation) {
        case 's':
            return sin(num);
        case 'c':
            return cos(num);
        case 't':
            return tan(num);
        default:
            return 0;
    }
}

// Function to perform exponential operations
float perform_exponential_operation(char operation, float num) {
    switch (operation) {
        case 'e':
            return exp(num);
        case 'l':
            return log(num);
        case 'L':
            return log10(num);
        default:
            return 0;
    }
}

// Function to perform constants
float perform_constant(char operation) {
    switch (operation) {
        case 'p':
            return M_PI;
        case 'e':
            return M_E;
        default:
            return 0;
    }
}

// Main function
int main() {
    // Declare variables
    float num1, num2, result;
    char operation, trig_operation, exp_operation, constant;

    // Take input from user
    printf("Enter the first number: ");
    scanf("%f", &num1);
    printf("Enter the second number: ");
    scanf("%f", &num2);
    printf("Enter the operation (+, -, *, /, %): ");
    scanf(" %c", &operation);
    printf("Enter the trigonometric operation (s, c, t): ");
    scanf(" %c", &trig_operation);
    printf("Enter the exponential operation (e, l, L): ");
    scanf(" %c", &exp_operation);
    printf("Enter the constant (p, e): ");
    scanf(" %c", &constant);

    // Perform arithmetic operation
    result = perform_operation(operation, num1, num2);

    // Perform trigonometric operation
    result = perform_trigonometric_operation(trig_operation, result);

    // Perform exponential operation
    result = perform_exponential_operation(exp_operation, result);

    // Perform constant
    result = perform_constant(constant);

    // Print result
    printf("Result: %.2f\n", result);

    return 0;
}