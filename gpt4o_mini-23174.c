//GPT-4o-mini DATASET v1.0 Category: Scientific Calculator Implementation ; Style: imaginative
#include <stdio.h>
#include <stdlib.h>
#include <math.h>

// Function declarations
void displayMenu();
double add(double a, double b);
double subtract(double a, double b);
double multiply(double a, double b);
double divide(double a, double b);
double power(double base, double exponent);
double squareRoot(double a);
double logarithm(double a);
double factorial(int n);
void clearBuffer();

int main() {
    int choice;
    double num1, num2, result;
    
    do {
        displayMenu();
        printf("Enter your choice (1-8): ");
        scanf("%d", &choice);

        if (choice >= 1 && choice <= 8) {
            if (choice < 7) {
                printf("Enter first number: ");
                scanf("%lf", &num1);
            }
            if (choice == 1) {
                printf("Enter second number: ");
                scanf("%lf", &num2);
                result = add(num1, num2);
                printf("Result: %.2f\n", result);
            } else if (choice == 2) {
                printf("Enter second number: ");
                scanf("%lf", &num2);
                result = subtract(num1, num2);
                printf("Result: %.2f\n", result);
            } else if (choice == 3) {
                printf("Enter second number: ");
                scanf("%lf", &num2);
                result = multiply(num1, num2);
                printf("Result: %.2f\n", result);
            } else if (choice == 4) {
                printf("Enter second number: ");
                scanf("%lf", &num2);
                if (num2 != 0) {
                    result = divide(num1, num2);
                    printf("Result: %.2f\n", result);
                } else {
                    printf("Error: Division by zero!\n");
                }
            } else if (choice == 5) {
                printf("Enter exponent: ");
                scanf("%lf", &num2);
                result = power(num1, num2);
                printf("Result: %.2f\n", result);
            } else if (choice == 6) {
                result = squareRoot(num1);
                printf("Result: %.2f\n", result);
            } else if (choice == 7) {
                int n = (int)num1;
                result = factorial(n);
                printf("Result: %.0f\n", result);
            }
        } else if (choice != 8) {
            printf("Invalid choice! Please try again.\n");
        }

        clearBuffer();
        printf("\n");

    } while (choice != 8);
    
    printf("Thank you for using the Scientific Calculator. Goodbye!\n");
    return 0;
}

void displayMenu() {
    printf("****************************\n");
    printf("       Scientific Calculator  \n");
    printf("****************************\n");
    printf("1. Addition\n");
    printf("2. Subtraction\n");
    printf("3. Multiplication\n");
    printf("4. Division\n");
    printf("5. Power\n");
    printf("6. Square Root\n");
    printf("7. Factorial\n");
    printf("8. Exit\n");
    printf("****************************\n");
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
    if (a < 0) {
        printf("Error: Cannot take square root of a negative number!\n");
        return -1;
    }
    return sqrt(a);
}

double logarithm(double a) {
    if (a <= 0) {
        printf("Error: Logarithm of non-positive number is undefined!\n");
        return -1;
    }
    return log(a);
}

double factorial(int n) {
    if (n < 0) {
        printf("Error: Factorial of negative number is undefined!\n");
        return -1;
    }
    double fact = 1;
    for (int i = 1; i <= n; i++) {
        fact *= i;
    }
    return fact;
}

void clearBuffer() {
    while (getchar() != '\n'); // Clear the input buffer
}