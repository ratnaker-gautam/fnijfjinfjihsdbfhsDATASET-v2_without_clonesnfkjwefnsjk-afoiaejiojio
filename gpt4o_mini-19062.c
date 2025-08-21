//GPT-4o-mini DATASET v1.0 Category: Scientific Calculator Implementation ; Style: post-apocalyptic
#include <stdio.h>
#include <stdlib.h>
#include <math.h>
#include <stdbool.h>

#define MAX_HISTORY 100

typedef struct {
    char operation[20];
    double operand1;
    double operand2;
    double result;
} CalculationHistory;

CalculationHistory history[MAX_HISTORY];
int historyCount = 0;

void addHistory(const char* operation, double operand1, double operand2, double result) {
    if (historyCount < MAX_HISTORY) {
        snprintf(history[historyCount].operation, 20, "%s", operation);
        history[historyCount].operand1 = operand1;
        history[historyCount].operand2 = operand2;
        history[historyCount].result = result;
        historyCount++;
    } else {
        printf("History limit reached. Oldest entry will be replaced.\n");
        for (int i = 1; i < MAX_HISTORY; i++) {
            history[i - 1] = history[i];
        }
        snprintf(history[MAX_HISTORY - 1].operation, 20, "%s", operation);
        history[MAX_HISTORY - 1].operand1 = operand1;
        history[MAX_HISTORY - 1].operand2 = operand2;
        history[MAX_HISTORY - 1].result = result;
    }
}

void displayHistory() {
    printf("\n--- Calculation History ---\n");
    for (int i = 0; i < historyCount; i++) {
        printf("%d: %s %.2lf and %.2lf = %.2lf\n",
               i + 1, history[i].operation,
               history[i].operand1, history[i].operand2,
               history[i].result);
    }
    printf("---------------------------\n");
}

double add(double a, double b) {
    double result = a + b;
    addHistory("Addition", a, b, result);
    return result;
}

double subtract(double a, double b) {
    double result = a - b;
    addHistory("Subtraction", a, b, result);
    return result;
}

double multiply(double a, double b) {
    double result = a * b;
    addHistory("Multiplication", a, b, result);
    return result;
}

double divide(double a, double b) {
    if (b == 0) {
        printf("Warning: Division by zero is not allowed!\n");
        return NAN;  // Not a Number
    }
    double result = a / b;
    addHistory("Division", a, b, result);
    return result;
}

double power(double base, double exp) {
    double result = pow(base, exp);
    addHistory("Power", base, exp, result);
    return result;
}

void clearHistory() {
    historyCount = 0;
    printf("History cleared.\n");
}

void intro() {
    printf("************************************\n");
    printf("   Welcome to the Post-Apocalyptic  \n");
    printf("        Scientific Calculator        \n");
    printf("************************************\n");
}

void displayMenu() {
    printf("\nSelect operation:\n");
    printf("1. Addition\n");
    printf("2. Subtraction\n");
    printf("3. Multiplication\n");
    printf("4. Division\n");
    printf("5. Power\n");
    printf("6. View History\n");
    printf("7. Clear History\n");
    printf("8. Exit\n");
}

int main() {
    intro();
    int choice;
    double num1, num2;

    while (true) {
        displayMenu();
        printf("Enter your choice: ");
        scanf("%d", &choice);
        
        if (choice == 8) {
            printf("Exiting the calculator. Stay safe!\n");
            break;
        }

        switch (choice) {
            case 1:
                printf("Enter two numbers: ");
                scanf("%lf %lf", &num1, &num2);
                printf("Result: %.2lf\n", add(num1, num2));
                break;
            case 2:
                printf("Enter two numbers: ");
                scanf("%lf %lf", &num1, &num2);
                printf("Result: %.2lf\n", subtract(num1, num2));
                break;
            case 3:
                printf("Enter two numbers: ");
                scanf("%lf %lf", &num1, &num2);
                printf("Result: %.2lf\n", multiply(num1, num2));
                break;
            case 4:
                printf("Enter two numbers: ");
                scanf("%lf %lf", &num1, &num2);
                printf("Result: %.2lf\n", divide(num1, num2));
                break;
            case 5:
                printf("Enter base and exponent: ");
                scanf("%lf %lf", &num1, &num2);
                printf("Result: %.2lf\n", power(num1, num2));
                break;
            case 6:
                displayHistory();
                break;
            case 7:
                clearHistory();
                break;
            default:
                printf("Invalid choice. Please try again.\n");
                break;
        }
    }

    return 0;
}