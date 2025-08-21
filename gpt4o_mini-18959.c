//GPT-4o-mini DATASET v1.0 Category: Arithmetic ; Style: ephemeral
#include <stdio.h>
#include <stdlib.h>
#include <math.h>

void welcomeMessage() {
    printf("Welcome to the Ephemeral Arithmetic Program!\n");
    printf("This program performs various arithmetic operations.\n");
    printf("Let's embark on a small journey of numbers!\n\n");
}

void displayMenu() {
    printf("Choose an operation:\n");
    printf("1. Addition\n");
    printf("2. Subtraction\n");
    printf("3. Multiplication\n");
    printf("4. Division\n");
    printf("5. Modulus\n");
    printf("6. Power\n");
    printf("7. Square Root\n");
    printf("8. Factorial\n");
    printf("9. Exit\n");
}

int add(int a, int b) {
    return a + b;
}

int subtract(int a, int b) {
    return a - b;
}

int multiply(int a, int b) {
    return a * b;
}

float divide(int a, int b) {
    if (b == 0) {
        printf("Error: Division by zero!\n");
        return 0; // Return 0 or any other indicator for error handling
    }
    return (float)a / (float)b;
}

int modulus(int a, int b) {
    if (b == 0) {
        printf("Error: Modulus by zero!\n");
        return 0; // Return 0 or any other indicator for error handling
    }
    return a % b;
}

double power(int base, int exponent) {
    return pow(base, exponent);
}

double squareRoot(int number) {
    if (number < 0) {
        printf("Error: Square root of negative number!\n");
        return -1; // Indicate error
    }
    return sqrt(number);
}

int factorial(int n) {
    if (n < 0) {
        printf("Error: Factorial of negative number!\n");
        return -1; // Indicate error
    }
    if (n == 0 || n == 1) {
        return 1;
    }
    int result = 1;
    for (int i = 2; i <= n; i++) {
        result *= i;
    }
    return result;
}

void performOperation(int choice) {
    int a, b, result;
    double floatResult;

    switch (choice) {
        case 1: // Addition
            printf("Enter two numbers: ");
            scanf("%d %d", &a, &b);
            printf("Result: %d + %d = %d\n", a, b, add(a, b));
            break;

        case 2: // Subtraction
            printf("Enter two numbers: ");
            scanf("%d %d", &a, &b);
            printf("Result: %d - %d = %d\n", a, b, subtract(a, b));
            break;

        case 3: // Multiplication
            printf("Enter two numbers: ");
            scanf("%d %d", &a, &b);
            printf("Result: %d * %d = %d\n", a, b, multiply(a, b));
            break;

        case 4: // Division
            printf("Enter two numbers: ");
            scanf("%d %d", &a, &b);
            floatResult = divide(a, b);
            if (b != 0) {
                printf("Result: %d / %d = %.2f\n", a, b, floatResult);
            }
            break;

        case 5: // Modulus
            printf("Enter two numbers: ");
            scanf("%d %d", &a, &b);
            result = modulus(a, b);
            if (b != 0) {
                printf("Result: %d %% %d = %d\n", a, b, result);
            }
            break;

        case 6: // Power
            printf("Enter base and exponent: ");
            scanf("%d %d", &a, &b);
            printf("Result: %d ^ %d = %.2f\n", a, b, power(a, b));
            break;

        case 7: // Square Root
            printf("Enter a number: ");
            scanf("%d", &a);
            floatResult = squareRoot(a);
            if (a >= 0) {
                printf("Result: sqrt(%d) = %.2f\n", a, floatResult);
            }
            break;

        case 8: // Factorial
            printf("Enter a number: ");
            scanf("%d", &a);
            result = factorial(a);
            if (a >= 0) {
                printf("Result: %d! = %d\n", a, result);
            }
            break;

        case 9: // Exit
            printf("Thank you for using the Ephemeral Arithmetic Program!\n");
            exit(0);
            break;

        default:
            printf("Invalid option! Please try again.\n");
    }
}

int main() {
    int choice;

    welcomeMessage();
    
    while (1) {
        displayMenu();
        printf("Enter your choice: ");
        scanf("%d", &choice);
        performOperation(choice);
        printf("\n");
    }
    
    return 0;
}