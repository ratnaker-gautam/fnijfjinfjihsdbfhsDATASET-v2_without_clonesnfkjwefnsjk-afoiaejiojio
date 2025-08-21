//Code Llama-13B DATASET v1.0 Category: Scientific Calculator Implementation ; Style: scientific
/*
 * Scientific Calculator Implementation
 *
 * This program provides a simple scientific calculator interface
 * for performing basic scientific calculations.
 */

#include <stdio.h>
#include <stdlib.h>
#include <math.h>

// Function to calculate the result of a given expression
double calculate(double x, double y, char op) {
    double result = 0.0;
    switch (op) {
        case '+':
            result = x + y;
            break;
        case '-':
            result = x - y;
            break;
        case '*':
            result = x * y;
            break;
        case '/':
            result = x / y;
            break;
        case '^':
            result = pow(x, y);
            break;
        case '%':
            result = fmod(x, y);
            break;
        default:
            printf("Invalid operator\n");
            break;
    }
    return result;
}

// Function to print the result of the calculation
void printResult(double result) {
    printf("Result: %f\n", result);
}

int main() {
    double x, y;
    char op;

    // Get the first number and operator from the user
    printf("Enter the first number: ");
    scanf("%lf", &x);
    printf("Enter the operator (+, -, *, /, ^, %): ");
    scanf(" %c", &op);

    // Get the second number from the user
    printf("Enter the second number: ");
    scanf("%lf", &y);

    // Calculate the result
    double result = calculate(x, y, op);

    // Print the result
    printResult(result);

    return 0;
}