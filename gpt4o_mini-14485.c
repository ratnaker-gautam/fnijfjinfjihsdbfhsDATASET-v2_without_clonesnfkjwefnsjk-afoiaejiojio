//GPT-4o-mini DATASET v1.0 Category: Scientific Calculator Implementation ; Style: futuristic
#include <stdio.h>
#include <stdlib.h>
#include <math.h>
#include <stdbool.h>
#include <string.h>

#define BUFFER_SIZE 1024
#define MAX_HISTORY 10

typedef struct {
    char history[MAX_HISTORY][BUFFER_SIZE];
    int count;
} History;

void displayMenu() {
    printf("\n==== Futuristic Scientific Calculator ====\n");
    printf("1. Addition (+)\n");
    printf("2. Subtraction (-)\n");
    printf("3. Multiplication (*)\n");
    printf("4. Division (/)\n");
    printf("5. Exponential (^)\n");
    printf("6. Square Root (sqrt)\n");
    printf("7. Trigonometric Functions (sin, cos, tan)\n");
    printf("8. Logarithm (log)\n");
    printf("9. History\n");
    printf("10. Exit\n");
    printf("=========================================\n");
    printf("Enter your choice: ");
}

void addHistory(History *history, const char *operation) {
    if (history->count < MAX_HISTORY) {
        strcpy(history->history[history->count], operation);
        history->count++;
    } else {
        for (int i = 1; i < MAX_HISTORY; i++) {
            strcpy(history->history[i - 1], history->history[i]);
        }
        strcpy(history->history[MAX_HISTORY - 1], operation);
    }
}

void displayHistory(History *history) {
    if (history->count == 0) {
        printf("No operation history available.\n");
        return;
    }
    printf("\n=== Operation History ===\n");
    for (int i = 0; i < history->count; i++) {
        printf("%d: %s\n", i + 1, history->history[i]);
    }
    printf("==========================\n");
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
    if (b == 0) {
        printf("Error: Division by zero.\n");
        return NAN;
    }
    return a / b;
}

double power(double base, double exponent) {
    return pow(base, exponent);
}

double squareRoot(double a) {
    if (a < 0) {
        printf("Error: Negative input for square root.\n");
        return NAN;
    }
    return sqrt(a);
}

double trigFunction(char *func, double angle) {
    if (strcmp(func, "sin") == 0) {
        return sin(angle);
    } else if (strcmp(func, "cos") == 0) {
        return cos(angle);
    } else if (strcmp(func, "tan") == 0) {
        return tan(angle);
    } else {
        printf("Unknown trigonometric function: %s\n", func);
        return NAN;
    }
}

double logarithm(double a) {
    if (a <= 0) {
        printf("Error: Logarithm of non-positive number.\n");
        return NAN;
    }
    return log(a);
}

int main() {
    History history = { .count = 0 };
    int choice;
    double num1, num2;
    char operation[BUFFER_SIZE];
    char trigFunc[10];
    
    while (true) {
        displayMenu();
        scanf("%d", &choice);
        
        if (choice == 10) {
            printf("Exiting the calculator. Farewell, space traveler!\n");
            break;
        }
        
        switch (choice) {
            case 1:
                printf("Enter two numbers: ");
                scanf("%lf %lf", &num1, &num2);
                snprintf(operation, BUFFER_SIZE, "%.2lf + %.2lf = %.2lf", num1, num2, add(num1, num2));
                printf("%s\n", operation);
                addHistory(&history, operation);
                break;
            case 2:
                printf("Enter two numbers: ");
                scanf("%lf %lf", &num1, &num2);
                snprintf(operation, BUFFER_SIZE, "%.2lf - %.2lf = %.2lf", num1, num2, subtract(num1, num2));
                printf("%s\n", operation);
                addHistory(&history, operation);
                break;
            case 3:
                printf("Enter two numbers: ");
                scanf("%lf %lf", &num1, &num2);
                snprintf(operation, BUFFER_SIZE, "%.2lf * %.2lf = %.2lf", num1, num2, multiply(num1, num2));
                printf("%s\n", operation);
                addHistory(&history, operation);
                break;
            case 4:
                printf("Enter two numbers: ");
                scanf("%lf %lf", &num1, &num2);
                snprintf(operation, BUFFER_SIZE, "%.2lf / %.2lf = %.2lf", num1, num2, divide(num1, num2));
                printf("%s\n", operation);
                addHistory(&history, operation);
                break;
            case 5:
                printf("Enter base and exponent: ");
                scanf("%lf %lf", &num1, &num2);
                snprintf(operation, BUFFER_SIZE, "%.2lf ^ %.2lf = %.2lf", num1, num2, power(num1, num2));
                printf("%s\n", operation);
                addHistory(&history, operation);
                break;
            case 6:
                printf("Enter a number: ");
                scanf("%lf", &num1);
                snprintf(operation, BUFFER_SIZE, "sqrt(%.2lf) = %.2lf", num1, squareRoot(num1));
                printf("%s\n", operation);
                addHistory(&history, operation);
                break;
            case 7:
                printf("Enter trigonometric function (sin/cos/tan) and angle in radians: ");
                scanf("%s %lf", trigFunc, &num1);
                snprintf(operation, BUFFER_SIZE, "%s(%.2lf) = %.2lf", trigFunc, num1, trigFunction(trigFunc, num1));
                printf("%s\n", operation);
                addHistory(&history, operation);
                break;
            case 8:
                printf("Enter a number for logarithm: ");
                scanf("%lf", &num1);
                snprintf(operation, BUFFER_SIZE, "log(%.2lf) = %.2lf", num1, logarithm(num1));
                printf("%s\n", operation);
                addHistory(&history, operation);
                break;
            case 9:
                displayHistory(&history);
                break;
            default:
                printf("Invalid choice. Please try again.\n");
        }
    }
    
    return 0;
}