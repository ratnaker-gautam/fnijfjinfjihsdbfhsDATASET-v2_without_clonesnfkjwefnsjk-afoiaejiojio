//GPT-4o-mini DATASET v1.0 Category: Scientific Calculator Implementation ; Style: mathematical
#include <stdio.h>
#include <stdlib.h>
#include <math.h>
#include <stdbool.h>

#define MAX_EXPRESSION_LENGTH 100

void display_menu() {
    printf("Scientific Calculator\n");
    printf("======================\n");
    printf("1. Basic Operations\n");
    printf("2. Trigonometric Functions\n");
    printf("3. Logarithm\n");
    printf("4. Exponential\n");
    printf("5. Exit\n");
    printf("======================\n");
    printf("Select an option: ");
}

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
    if (b == 0) {
        printf("Error: Division by zero.\n");
        return 0;
    }
    return a / b;
}

double sine(double angle) {
    return sin(angle * (M_PI / 180)); // Convert to radians
}

double cosine(double angle) {
    return cos(angle * (M_PI / 180)); // Convert to radians
}

double tangent(double angle) {
    return tan(angle * (M_PI / 180)); // Convert to radians
}

double logarithm(double value) {
    if (value <= 0) {
        printf("Error: Logarithm of non-positive values.\n");
        return 0;
    }
    return log(value);
}

double exponential(double value) {
    return exp(value);
}

void calculate_basic_operations() {
    double num1, num2;
    char operator;

    printf("Enter expression (a operator b): ");
    scanf("%lf %c %lf", &num1, &operator, &num2);

    switch (operator) {
        case '+':
            printf("Result: %.2lf\n", add(num1, num2));
            break;
        case '-':
            printf("Result: %.2lf\n", subtract(num1, num2));
            break;
        case '*':
            printf("Result: %.2lf\n", multiply(num1, num2));
            break;
        case '/':
            printf("Result: %.2lf\n", divide(num1, num2));
            break;
        default:
            printf("Error: Unsupported operator.\n");
    }
}

void calculate_trigonometric_functions() {
    double angle;
    char function;

    printf("Enter function (s for sine, c for cosine, t for tangent): ");
    scanf(" %c", &function);
    printf("Enter angle in degrees: ");
    scanf("%lf", &angle);

    switch (function) {
        case 's':
            printf("Result: %.2lf\n", sine(angle));
            break;
        case 'c':
            printf("Result: %.2lf\n", cosine(angle));
            break;
        case 't':
            printf("Result: %.2lf\n", tangent(angle));
            break;
        default:
            printf("Error: Unsupported trigonometric function.\n");
    }
}

void calculate_logarithm() {
    double value;

    printf("Enter value for logarithm: ");
    scanf("%lf", &value);
    printf("Result: %.2lf\n", logarithm(value));
}

void calculate_exponential() {
    double value;

    printf("Enter exponent: ");
    scanf("%lf", &value);
    printf("Result: %.2lf\n", exponential(value));
}

int main() {
    int choice;

    while (true) {
        display_menu();
        scanf("%d", &choice);

        switch (choice) {
            case 1:
                calculate_basic_operations();
                break;
            case 2:
                calculate_trigonometric_functions();
                break;
            case 3:
                calculate_logarithm();
                break;
            case 4:
                calculate_exponential();
                break;
            case 5:
                printf("Exiting the calculator. Goodbye!\n");
                exit(0);
            default:
                printf("Error: Invalid choice. Please try again.\n");
        }
        printf("\n");
    }

    return 0;
}