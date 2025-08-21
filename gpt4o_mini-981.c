//GPT-4o-mini DATASET v1.0 Category: Scientific Calculator Implementation ; Style: secure
#include <stdio.h>
#include <stdlib.h>
#include <math.h>

// Function prototypes
void displayMenu();
void performOperation(int choice);
double add(double a, double b);
double subtract(double a, double b);
double multiply(double a, double b);
double divide(double a, double b);
double power(double base, double exponent);
double squareRoot(double number);
void handleInvalidChoice();

int main() {
    int choice;
    
    while (1) {
        displayMenu();
        printf("Enter your choice (1-8) or 9 to exit: ");
        if (scanf("%d", &choice) != 1) {
            handleInvalidChoice();
            while (getchar() != '\n'); // Clear the input buffer
            continue;
        }

        if (choice == 9) {
            printf("Exiting the calculator. Goodbye!\n");
            break;
        }

        performOperation(choice);
    }

    return 0;
}

void displayMenu() {
    printf("\n--- Scientific Calculator ---\n");
    printf("1. Add\n");
    printf("2. Subtract\n");
    printf("3. Multiply\n");
    printf("4. Divide\n");
    printf("5. Power\n");
    printf("6. Square Root\n");
    printf("7. Exit\n");
    printf("-----------------------------\n");
}

void performOperation(int choice) {
    double num1, num2, result;

    switch (choice) {
        case 1:
            printf("Enter two numbers: ");
            if (scanf("%lf %lf", &num1, &num2) != 2) {
                handleInvalidChoice();
                return;
            }
            result = add(num1, num2);
            printf("Result: %.2lf\n", result);
            break;
        case 2:
            printf("Enter two numbers: ");
            if (scanf("%lf %lf", &num1, &num2) != 2) {
                handleInvalidChoice();
                return;
            }
            result = subtract(num1, num2);
            printf("Result: %.2lf\n", result);
            break;
        case 3:
            printf("Enter two numbers: ");
            if (scanf("%lf %lf", &num1, &num2) != 2) {
                handleInvalidChoice();
                return;
            }
            result = multiply(num1, num2);
            printf("Result: %.2lf\n", result);
            break;
        case 4:
            printf("Enter two numbers: ");
            if (scanf("%lf %lf", &num1, &num2) != 2) {
                handleInvalidChoice();
                return;
            }
            if (num2 == 0) {
                printf("Error: Division by zero is not allowed.\n");
            } else {
                result = divide(num1, num2);
                printf("Result: %.2lf\n", result);
            }
            break;
        case 5:
            printf("Enter base and exponent: ");
            if (scanf("%lf %lf", &num1, &num2) != 2) {
                handleInvalidChoice();
                return;
            }
            result = power(num1, num2);
            printf("Result: %.2lf\n", result);
            break;
        case 6:
            printf("Enter a number: ");
            if (scanf("%lf", &num1) != 1) {
                handleInvalidChoice();
                return;
            }
            if (num1 < 0) {
                printf("Error: Square root of a negative number is not defined.\n");
            } else {
                result = squareRoot(num1);
                printf("Result: %.2lf\n", result);
            }
            break;
        default:
            handleInvalidChoice();
            break;
    }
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

double squareRoot(double number) {
    return sqrt(number);
}

void handleInvalidChoice() {
    printf("Invalid input, please try again.\n");
}