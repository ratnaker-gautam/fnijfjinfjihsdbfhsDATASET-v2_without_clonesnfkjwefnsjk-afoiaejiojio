//GPT-4o-mini DATASET v1.0 Category: Scientific Calculator Implementation ; Style: decentralized
#include <stdio.h>
#include <stdlib.h>
#include <math.h>

// Function Declarations
void performAddition();
void performSubtraction();
void performMultiplication();
void performDivision();
void performSquareRoot();
void performPower();
void performLogarithm();
void performTrigonometricFunctions();
void showMenu();

// Calculate basic arithmetic operations
void performAddition() {
    double num1, num2;
    printf("Enter two numbers: ");
    scanf("%lf %lf", &num1, &num2);
    printf("Result: %.2lf\n", num1 + num2);
}

void performSubtraction() {
    double num1, num2;
    printf("Enter two numbers: ");
    scanf("%lf %lf", &num1, &num2);
    printf("Result: %.2lf\n", num1 - num2);
}

void performMultiplication() {
    double num1, num2;
    printf("Enter two numbers: ");
    scanf("%lf %lf", &num1, &num2);
    printf("Result: %.2lf\n", num1 * num2);
}

void performDivision() {
    double num1, num2;
    printf("Enter two numbers: ");
    scanf("%lf %lf", &num1, &num2);
    if (num2 != 0)
        printf("Result: %.2lf\n", num1 / num2);
    else
        printf("Error: Division by zero is undefined.\n");
}

void performSquareRoot() {
    double num;
    printf("Enter a number: ");
    scanf("%lf", &num);
    if (num >= 0)
        printf("Result: %.2lf\n", sqrt(num));
    else
        printf("Error: Cannot compute square root of negative number.\n");
}

void performPower() {
    double base, exponent;
    printf("Enter base and exponent: ");
    scanf("%lf %lf", &base, &exponent);
    printf("Result: %.2lf\n", pow(base, exponent));
}

void performLogarithm() {
    double num;
    printf("Enter a number: ");
    scanf("%lf", &num);
    if (num > 0)
        printf("Result: %.2lf\n", log(num));
    else
        printf("Error: Logarithm of non-positive number is undefined.\n");
}

void performTrigonometricFunctions() {
    double angle;
    printf("Enter angle in degrees: ");
    scanf("%lf", &angle);
    // Convert degrees to radians
    double radians = angle * (M_PI / 180.0);
    printf("sin(%.2lf) = %.2lf\n", angle, sin(radians));
    printf("cos(%.2lf) = %.2lf\n", angle, cos(radians));
    printf("tan(%.2lf) = %.2lf\n", angle, tan(radians));
}

// Show the menu to the user
void showMenu() {
    printf("\n=== Scientific Calculator ===\n");
    printf("1. Addition\n");
    printf("2. Subtraction\n");
    printf("3. Multiplication\n");
    printf("4. Division\n");
    printf("5. Square Root\n");
    printf("6. Power\n");
    printf("7. Logarithm (Base e)\n");
    printf("8. Trigonometric Functions (sin, cos, tan)\n");
    printf("0. Exit\n");
}

int main() {
    int choice;
    do {
        showMenu();
        printf("Select an operation: ");
        scanf("%d", &choice);
        switch(choice) {
            case 1: performAddition(); break;
            case 2: performSubtraction(); break;
            case 3: performMultiplication(); break;
            case 4: performDivision(); break;
            case 5: performSquareRoot(); break;
            case 6: performPower(); break;
            case 7: performLogarithm(); break;
            case 8: performTrigonometricFunctions(); break;
            case 0: printf("Exiting...\n"); break;
            default: printf("Invalid choice! Please try again.\n");
        }
    } while(choice != 0);

    return 0;
}