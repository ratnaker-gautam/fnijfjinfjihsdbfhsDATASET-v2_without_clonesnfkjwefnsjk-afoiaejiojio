//GPT-4o-mini DATASET v1.0 Category: Scientific Calculator Implementation ; Style: complex
#include <stdio.h>
#include <stdlib.h>
#include <math.h>

#define BUFFER_SIZE 256

enum Operations {
    ADD = 1,
    SUBTRACT,
    MULTIPLY,
    DIVIDE,
    POWER,
    SQUARE_ROOT,
    LOG,
    EXIT
};

void displayMenu() {
    printf("Scientific Calculator\n");
    printf("=====================\n");
    printf("1. Addition\n");
    printf("2. Subtraction\n");
    printf("3. Multiplication\n");
    printf("4. Division\n");
    printf("5. Power (x^y)\n");
    printf("6. Square Root\n");
    printf("7. Logarithm (base e)\n");
    printf("8. Exit\n");
    printf("=====================\n");
}

double performAddition(double a, double b) {
    return a + b;
}

double performSubtraction(double a, double b) {
    return a - b;
}

double performMultiplication(double a, double b) {
    return a * b;
}

double performDivision(double a, double b) {
    if (b == 0) {
        printf("Error: Division by zero is undefined.\n");
        return NAN;  // Not a Number
    }
    return a / b;
}

double performPower(double base, double exponent) {
    return pow(base, exponent);
}

double performSquareRoot(double number) {
    if (number < 0) {
        printf("Error: Cannot take square root of a negative number.\n");
        return NAN;  // Not a Number
    }
    return sqrt(number);
}

double performLogarithm(double number) {
    if (number <= 0) {
        printf("Error: Logarithm of non-positive number is undefined.\n");
        return NAN;  // Not a Number
    }
    return log(number);
}

void handleOperation(int operation) {
    double num1, num2, result;
    
    switch (operation) {
        case ADD:
            printf("Enter two numbers (a b): ");
            scanf("%lf %lf", &num1, &num2);
            result = performAddition(num1, num2);
            printf("Result: %.2lf\n", result);
            break;
        case SUBTRACT:
            printf("Enter two numbers (a b): ");
            scanf("%lf %lf", &num1, &num2);
            result = performSubtraction(num1, num2);
            printf("Result: %.2lf\n", result);
            break;
        case MULTIPLY:
            printf("Enter two numbers (a b): ");
            scanf("%lf %lf", &num1, &num2);
            result = performMultiplication(num1, num2);
            printf("Result: %.2lf\n", result);
            break;
        case DIVIDE:
            printf("Enter two numbers (a b): ");
            scanf("%lf %lf", &num1, &num2);
            result = performDivision(num1, num2);
            if (!isnan(result)) {
                printf("Result: %.2lf\n", result);
            }
            break;
        case POWER:
            printf("Enter base and exponent (base exponent): ");
            scanf("%lf %lf", &num1, &num2);
            result = performPower(num1, num2);
            printf("Result: %.2lf\n", result);
            break;
        case SQUARE_ROOT:
            printf("Enter a number: ");
            scanf("%lf", &num1);
            result = performSquareRoot(num1);
            if (!isnan(result)) {
                printf("Result: %.2lf\n", result);
            }
            break;
        case LOG:
            printf("Enter a number: ");
            scanf("%lf", &num1);
            result = performLogarithm(num1);
            if (!isnan(result)) {
                printf("Result: %.2lf\n", result);
            }
            break;
        default:
            printf("Invalid operation selected.\n");
    }
}

int main() {
    int operation;
    
    while (1) {
        displayMenu();
        printf("Select an operation (1-8): ");
        scanf("%d", &operation);
        
        if (operation == EXIT) {
            printf("Exiting the calculator. Goodbye!\n");
            break;
        }
        
        handleOperation(operation);
    }
    
    return 0;
}