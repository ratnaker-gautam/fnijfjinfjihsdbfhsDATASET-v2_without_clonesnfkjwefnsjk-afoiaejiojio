//GPT-4o-mini DATASET v1.0 Category: Math exercise ; Style: retro
#include <stdio.h>
#include <stdlib.h>
#include <math.h>

#define MAX_OPERATIONS 100
#define MAX_LENGTH 60

void displayMenu();
double add(double a, double b);
double subtract(double a, double b);
double multiply(double a, double b);
double divide(double a, double b);
double power(double base, int exp);
void executeOperation(int operation, double num1, double num2);
void logOperation(int operation, double num1, double num2, double result, int *logIndex, double log[MAX_OPERATIONS][3]);
void viewLog(int logIndex, double log[MAX_OPERATIONS][3]);
void clearLog(int *logIndex);

int main() {
    int operation;
    double num1, num2;
    int logIndex = 0;
    double operationLog[MAX_OPERATIONS][3]; // For logging operations: {operation, num1, num2, result}

    printf("Welcome to the Retro Math Application!\n");
    printf("Let's perform some mathematical operations.\n");

    while (1) {
        displayMenu();
        printf("Select an operation (1-7) or 0 to Exit: ");
        scanf("%d", &operation);

        if (operation == 0) {
            printf("Exiting the program. Goodbye!\n");
            break;
        }

        if (operation == 6) {
            viewLog(logIndex, operationLog);
            continue;
        }

        if (operation == 7) {
            clearLog(&logIndex);
            printf("Operation log cleared.\n");
            continue;
        }

        if (operation < 1 || operation > 5) {
            printf("Invalid operation! Please choose again.\n");
            continue;
        }

        printf("Enter the first number: ");
        scanf("%lf", &num1);
        if (operation != 5) { // Only ask for second number on operations that need it
            printf("Enter the second number: ");
            scanf("%lf", &num2);
        }

        double result;
        switch (operation) {
            case 1:
                result = add(num1, num2);
                break;
            case 2:
                result = subtract(num1, num2);
                break;
            case 3:
                result = multiply(num1, num2);
                break;
            case 4:
                result = divide(num1, num2);
                break;
            case 5:
                printf("Enter the exponent: ");
                int exp;
                scanf("%d", &exp);
                result = power(num1, exp);
                break;
            default:
                printf("Something went wrong! Please try again.\n");
                continue;
        }

        printf("The result is: %.2f\n", result);
        logOperation(operation, num1, num2, result, &logIndex, operationLog);
    }

    return 0;
}

void displayMenu() {
    printf("\nSelect an operation:\n");
    printf("1. Addition\n");
    printf("2. Subtraction\n");
    printf("3. Multiplication\n");
    printf("4. Division\n");
    printf("5. Power\n");
    printf("6. View Operation Log\n");
    printf("7. Clear Operation Log\n");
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
        printf("Error: Division by zero!\n");
        return 0; // Return 0 for division by zero
    }
}

double power(double base, int exp) {
    return pow(base, exp);
}

void logOperation(int operation, double num1, double num2, double result, int *logIndex, double log[MAX_OPERATIONS][3]) {
    if (*logIndex < MAX_OPERATIONS) {
        log[*logIndex][0] = operation;  // Operation code
        log[*logIndex][1] = num1;       // First number
        log[*logIndex][2] = num2;       // Second number (or exponent)
        (*logIndex)++;
    } else {
        printf("Operation log is full, cannot log new data.\n");
    }
}

void viewLog(int logIndex, double log[MAX_OPERATIONS][3]) {
    printf("\n--- Operation Log ---\n");
    printf("Op No | Num1 | Num2 | Result\n");
    printf("-----------------------------\n");
    for (int i = 0; i < logIndex; i++) {
        printf("%d     | %.2f | %.2f | Result: %.2f\n", (int)log[i][0], log[i][1], log[i][2], log[i][1] + log[i][2]);
    }
    printf("-----------------------------\n");
}

void clearLog(int *logIndex) {
    *logIndex = 0; // Reset log index
}