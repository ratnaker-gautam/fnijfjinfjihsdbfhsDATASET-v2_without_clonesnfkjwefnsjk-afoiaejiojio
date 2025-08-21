//GPT-4o-mini DATASET v1.0 Category: Scientific Calculator Implementation ; Style: introspective
#include <stdio.h>
#include <stdlib.h>
#include <math.h>

// Function prototypes for basic arithmetic operations
double add(double a, double b);
double subtract(double a, double b);
double multiply(double a, double b);
double divide(double a, double b);
double power(double base, double exponent);
double square_root(double a);
void display_menu();
void calculate_and_display(double a, double b, char operator);

int main() {
    double num1, num2;
    char operator;
    int keepCalculation = 1;

    // Introduction to the calculator
    printf("Welcome to the C Scientific Calculator!\n");
    printf("This calculator can perform basic arithmetic operations and more.\n");

    while (keepCalculation) {
        display_menu();
        printf("Enter an operator (+, -, *, /, ^, sqrt) or 'e' to exit: ");
        scanf(" %c", &operator);

        if (operator == 'e') {
            keepCalculation = 0;
            printf("Exiting the calculator. Goodbye!\n");
            break;
        }

        if (operator == 's') {
            printf("Enter the number for square root calculation: ");
            scanf("%lf", &num1);
            printf("Result: sqrt(%.2lf) = %.2lf\n", num1, square_root(num1));
            continue;
        }

        printf("Enter first number: ");
        scanf("%lf", &num1);
        printf("Enter second number: ");
        scanf("%lf", &num2);

        calculate_and_display(num1, num2, operator);
    }
    return 0;
}

void display_menu() {
    printf("\nAvailable operations:\n");
    printf(" + : Addition\n");
    printf(" - : Subtraction\n");
    printf(" * : Multiplication\n");
    printf(" / : Division\n");
    printf(" ^ : Power\n");
    printf(" s : Square Root\n");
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
    if (b != 0) {
        return a / b;
    } else {
        printf("Error! Division by zero.\n");
        exit(EXIT_FAILURE);
    }
}

double power(double base, double exponent) {
    return pow(base, exponent);
}

double square_root(double a) {
    if (a < 0) {
        printf("Error! Square root of negative number.\n");
        exit(EXIT_FAILURE);
    }
    return sqrt(a);
}

void calculate_and_display(double a, double b, char operator) {
    double result;

    switch (operator) {
        case '+':
            result = add(a, b);
            printf("Result: %.2lf + %.2lf = %.2lf\n", a, b, result);
            break;
        case '-':
            result = subtract(a, b);
            printf("Result: %.2lf - %.2lf = %.2lf\n", a, b, result);
            break;
        case '*':
            result = multiply(a, b);
            printf("Result: %.2lf * %.2lf = %.2lf\n", a, b, result);
            break;
        case '/':
            result = divide(a, b);
            printf("Result: %.2lf / %.2lf = %.2lf\n", a, b, result);
            break;
        case '^':
            result = power(a, b);
            printf("Result: %.2lf ^ %.2lf = %.2lf\n", a, b, result);
            break;
        default:
            printf("Invalid operator! Please try again.\n");
            break;
    }
}