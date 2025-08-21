//GPT-4o-mini DATASET v1.0 Category: Scientific Calculator Implementation ; Style: multivariable
#include <stdio.h>
#include <stdlib.h>
#include <math.h>

#define MAX_HISTORY 100

typedef struct {
    char operation[20];
    double operand1;
    double operand2;
    double result;
} History;

History calcHistory[MAX_HISTORY];
int historyCount = 0;

void addToHistory(const char *operation, double op1, double op2, double result) {
    if (historyCount < MAX_HISTORY) {
        snprintf(calcHistory[historyCount].operation, sizeof(calcHistory[historyCount].operation), "%s", operation);
        calcHistory[historyCount].operand1 = op1;
        calcHistory[historyCount].operand2 = op2;
        calcHistory[historyCount].result = result;
        historyCount++;
    } else {
        printf("History is full. Cannot save more operations.\n");
    }
}

void displayHistory() {
    printf("\nCalculation History:\n");
    for (int i = 0; i < historyCount; i++) {
        printf("%d: %s (%.2f, %.2f) = %.2f\n", i + 1, calcHistory[i].operation, calcHistory[i].operand1, calcHistory[i].operand2, calcHistory[i].result);
    }
}

double add(double a, double b) {
    double result = a + b;
    addToHistory("Addition", a, b, result);
    return result;
}

double subtract(double a, double b) {
    double result = a - b;
    addToHistory("Subtraction", a, b, result);
    return result;
}

double multiply(double a, double b) {
    double result = a * b;
    addToHistory("Multiplication", a, b, result);
    return result;
}

double divide(double a, double b) {
    if (b == 0) {
        printf("Error: Division by zero.\n");
        return NAN;
    }
    double result = a / b;
    addToHistory("Division", a, b, result);
    return result;
}

double power(double base, double exp) {
    double result = pow(base, exp);
    addToHistory("Power", base, exp, result);
    return result;
}

double squareRoot(double a) {
    if (a < 0) {
        printf("Error: Negative input for square root.\n");
        return NAN;
    }
    double result = sqrt(a);
    addToHistory("Square Root", a, 0, result);
    return result;
}

void printMenu() {
    printf("\nScientific Calculator Menu:\n");
    printf("1. Addition\n");
    printf("2. Subtraction\n");
    printf("3. Multiplication\n");
    printf("4. Division\n");
    printf("5. Power\n");
    printf("6. Square Root\n");
    printf("7. Show History\n");
    printf("8. Exit\n");
}

int main() {
    int choice;
    double op1, op2;

    while (1) {
        printMenu();
        printf("Enter your choice: ");
        scanf("%d", &choice);

        switch (choice) {
            case 1:
                printf("Enter two numbers: ");
                scanf("%lf %lf", &op1, &op2);
                printf("Result: %.2f\n", add(op1, op2));
                break;
            case 2:
                printf("Enter two numbers: ");
                scanf("%lf %lf", &op1, &op2);
                printf("Result: %.2f\n", subtract(op1, op2));
                break;
            case 3:
                printf("Enter two numbers: ");
                scanf("%lf %lf", &op1, &op2);
                printf("Result: %.2f\n", multiply(op1, op2));
                break;
            case 4:
                printf("Enter two numbers: ");
                scanf("%lf %lf", &op1, &op2);
                printf("Result: %.2f\n", divide(op1, op2));
                break;
            case 5:
                printf("Enter base and exponent: ");
                scanf("%lf %lf", &op1, &op2);
                printf("Result: %.2f\n", power(op1, op2));
                break;
            case 6:
                printf("Enter a number: ");
                scanf("%lf", &op1);
                printf("Result: %.2f\n", squareRoot(op1));
                break;
            case 7:
                displayHistory();
                break;
            case 8:
                printf("Exiting the calculator. Goodbye!\n");
                exit(0);
            default:
                printf("Invalid choice. Please try again.\n");
        }
    }

    return 0;
}