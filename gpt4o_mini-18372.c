//GPT-4o-mini DATASET v1.0 Category: Scientific Calculator Implementation ; Style: enthusiastic
#include <stdio.h>
#include <stdlib.h>
#include <math.h>

// Function Declarations
void add();
void subtract();
void multiply();
void divide();
void exponentiation();
void trigonometricFunctions();
void menu();

int main() {
    printf("****************************************\n");
    printf("       Welcome to the Scientific Calculator!\n");
    printf("****************************************\n");
    menu();
    return 0;
}

void menu() {
    int choice;
    do {
        printf("\nChoose an operation:\n");
        printf("1. Addition\n");
        printf("2. Subtraction\n");
        printf("3. Multiplication\n");
        printf("4. Division\n");
        printf("5. Exponentiation\n");
        printf("6. Trigonometric Functions (sin, cos, tan)\n");
        printf("7. Exit\n");
        printf("Enter your choice (1-7): ");
        scanf("%d", &choice);

        switch (choice) {
            case 1:
                add();
                break;
            case 2:
                subtract();
                break;
            case 3:
                multiply();
                break;
            case 4:
                divide();
                break;
            case 5:
                exponentiation();
                break;
            case 6:
                trigonometricFunctions();
                break;
            case 7:
                printf("Thank you for using the calculator! Goodbye!\n");
                break;
            default:
                printf("Invalid choice! Please choose a number between 1-7.\n");
        }
    } while (choice != 7);
}

void add() {
    double a, b;
    printf("Enter two numbers to add: ");
    scanf("%lf %lf", &a, &b);
    printf("Result: %.2lf + %.2lf = %.2lf\n", a, b, a + b);
}

void subtract() {
    double a, b;
    printf("Enter two numbers to subtract: ");
    scanf("%lf %lf", &a, &b);
    printf("Result: %.2lf - %.2lf = %.2lf\n", a, b, a - b);
}

void multiply() {
    double a, b;
    printf("Enter two numbers to multiply: ");
    scanf("%lf %lf", &a, &b);
    printf("Result: %.2lf * %.2lf = %.2lf\n", a, b, a * b);
}

void divide() {
    double a, b;
    printf("Enter two numbers to divide (a/b): ");
    scanf("%lf %lf", &a, &b);
    if (b != 0) {
        printf("Result: %.2lf / %.2lf = %.2lf\n", a, b, a / b);
    } else {
        printf("Error! Division by zero is not allowed.\n");
    }
}

void exponentiation() {
    double base, exp;
    printf("Enter base and exponent: ");
    scanf("%lf %lf", &base, &exp);
    printf("Result: %.2lf ^ %.2lf = %.2lf\n", base, exp, pow(base, exp));
}

void trigonometricFunctions() {
    double angle;
    printf("Enter an angle in degrees: ");
    scanf("%lf", &angle);
    angle = angle * (M_PI / 180.0); // Convert degrees to radians

    printf("sin(%.2lf°) = %.2lf\n", angle * (180.0 / M_PI), sin(angle));
    printf("cos(%.2lf°) = %.2lf\n", angle * (180.0 / M_PI), cos(angle));
    printf("tan(%.2lf°) = %.2lf\n", angle * (180.0 / M_PI), tan(angle));
}