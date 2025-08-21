//GPT-4o-mini DATASET v1.0 Category: Scientific Calculator Implementation ; Style: sophisticated
#include <stdio.h>
#include <stdlib.h>
#include <math.h>
#include <stdbool.h>

void displayMenu();
double add(double a, double b);
double subtract(double a, double b);
double multiply(double a, double b);
double divide(double a, double b);
double power(double base, double exponent);
double squareRoot(double a);
void calculate();

int main() {
    calculate();
    return 0;
}

void calculate() {
    char operator;
    double num1, num2, result;

    while (true) {
        displayMenu();
        printf("Enter an operator (or 'q' to quit): ");
        scanf(" %c", &operator);

        if (operator == 'q') {
            printf("Exiting the calculator. Goodbye!\n");
            break;
        }

        if (operator == 's') {
            printf("Enter a number to calculate its square root: ");
            scanf("%lf", &num1);
            if (num1 < 0) {
                printf("Error: Square root of negative number is not allowed.\n");
            } else {
                result = squareRoot(num1);
                printf("Square root of %.2f is %.2f\n", num1, result);
            }
            continue;
        }

        printf("Enter first number: ");
        scanf("%lf", &num1);
        printf("Enter second number: ");
        scanf("%lf", &num2);

        switch (operator) {
            case '+':
                result = add(num1, num2);
                printf("%.2f + %.2f = %.2f\n", num1, num2, result);
                break;
            case '-':
                result = subtract(num1, num2);
                printf("%.2f - %.2f = %.2f\n", num1, num2, result);
                break;
            case '*':
                result = multiply(num1, num2);
                printf("%.2f * %.2f = %.2f\n", num1, num2, result);
                break;
            case '/':
                if (num2 != 0) {
                    result = divide(num1, num2);
                    printf("%.2f / %.2f = %.2f\n", num1, num2, result);
                } else {
                    printf("Error: Division by zero is not allowed.\n");
                }
                break;
            case '^':
                result = power(num1, num2);
                printf("%.2f ^ %.2f = %.2f\n", num1, num2, result);
                break;
            default:
                printf("Error: Invalid operator. Please try again.\n");
        }
    }
}

void displayMenu() {
    printf("\n--- C Scientific Calculator ---\n");
    printf("Available operations:\n");
    printf(" + : Addition\n");
    printf(" - : Subtraction\n");
    printf(" * : Multiplication\n");
    printf(" / : Division\n");
    printf(" ^ : Power\n");
    printf(" s : Square Root\n");
    printf(" q : Quit\n");
    printf("------------------------------\n");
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
    return a / b;
}

double power(double base, double exponent) {
    return pow(base, exponent);
}

double squareRoot(double a) {
    return sqrt(a);
}