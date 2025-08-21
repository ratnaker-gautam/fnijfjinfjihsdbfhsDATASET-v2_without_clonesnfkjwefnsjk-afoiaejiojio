//Code Llama-13B DATASET v1.0 Category: Scientific Calculator Implementation ; Style: complex
/*
 * Scientific Calculator Implementation in C
 * Author: [Your Name]
 * Date: [Today's Date]
 */

#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <math.h>

// Function Prototypes
void getInput(double*);
void calculate(double);
void printResult(double);

// Main Function
int main() {
    double input;
    char operation;

    // Get input from user
    getInput(&input);

    // Get operation from user
    printf("Enter operation: ");
    scanf(" %c", &operation);

    // Calculate result
    calculate(input);

    // Print result
    printResult(input);

    return 0;
}

// Function to get input from user
void getInput(double* input) {
    printf("Enter number: ");
    scanf("%lf", input);
}

// Function to calculate result
void calculate(double input) {
    double result;
    char operation;

    // Get operation from user
    printf("Enter operation: ");
    scanf(" %c", &operation);

    // Perform calculation
    switch (operation) {
        case '+':
            result = input + input;
            break;
        case '-':
            result = input - input;
            break;
        case '*':
            result = input * input;
            break;
        case '/':
            result = input / input;
            break;
        case '^':
            result = pow(input, input);
            break;
        case '!':
            result = factorial(input);
            break;
        default:
            printf("Invalid operation!\n");
            break;
    }
}

// Function to print result
void printResult(double result) {
    printf("Result: %f\n", result);
}

// Function to calculate factorial
int factorial(int n) {
    int result = 1;
    for (int i = 1; i <= n; i++) {
        result *= i;
    }
    return result;
}