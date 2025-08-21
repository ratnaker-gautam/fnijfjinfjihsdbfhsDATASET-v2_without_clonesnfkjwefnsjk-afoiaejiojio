//Code Llama-13B DATASET v1.0 Category: Scientific Calculator Implementation ; Style: authentic
// Scientific Calculator Implementation in C

#include <stdio.h>
#include <stdlib.h>
#include <math.h>

// Define functions for each operation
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

double exponent(double a, double b) {
    return pow(a, b);
}

// Define function to handle user input and perform calculations
void calculate() {
    double num1, num2, result;
    char operation;

    printf("Enter two numbers: ");
    scanf("%lf %lf", &num1, &num2);
    printf("Enter an operation (+, -, *, /, ^): ");
    scanf(" %c", &operation);

    // Call the appropriate function based on the operation
    switch (operation) {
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
            result = exponent(num1, num2);
            break;
        default:
            printf("Invalid operation\n");
            return;
    }

    printf("Result: %lf\n", result);
}

int main() {
    calculate();
    return 0;
}