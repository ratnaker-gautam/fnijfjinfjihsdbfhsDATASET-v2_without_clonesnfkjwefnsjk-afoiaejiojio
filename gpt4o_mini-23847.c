//GPT-4o-mini DATASET v1.0 Category: Scientific Calculator Implementation ; Style: mind-bending
#include <stdio.h>
#include <stdlib.h>
#include <math.h>

#define MAX_EXPRESSION_LENGTH 100

// Function prototypes
void displayMenu();
double calculate(double num1, double num2, char operator);
void getExpression(char* expression, double* num1, char* operator, double* num2);
void performCalculation();

int main() {
    printf("===================================\n");
    printf("      WELCOME TO MY SCI CALC\n");
    printf("===================================\n");
    performCalculation();
    return 0;
}

void performCalculation() {
    char expression[MAX_EXPRESSION_LENGTH];
    double num1, num2;
    char operator;

    while (1) {
        printf("\nEnter an expression (or type 'exit' to quit): ");
        fgets(expression, MAX_EXPRESSION_LENGTH, stdin);

        // Check for exit command
        if (strncmp(expression, "exit", 4) == 0) {
            printf("Goodbye! Thanks for using the calculator.\n");
            break;
        }

        // Parse the expression
        getExpression(expression, &num1, &operator, &num2);

        // Perform the calculation
        double result = calculate(num1, num2, operator);
        printf("Result: %.2lf\n", result);
    }
}

void displayMenu() {
    printf("Available Operations:\n");
    printf("1. Addition (+)\n");
    printf("2. Subtraction (-)\n");
    printf("3. Multiplication (*)\n");
    printf("4. Division (/)\n");
    printf("5. Power (^)\n");
    printf("6. Square Root (sqrt)\n");
}

double calculate(double num1, double num2, char operator) {
    switch (operator) {
        case '+':
            return num1 + num2;
        case '-':
            return num1 - num2;
        case '*':
            return num1 * num2;
        case '/':
            if (num2 != 0) {
                return num1 / num2;
            } else {
                printf("Error: Division by zero!\n");
                return 0; // Return 0 in case of an error
            }
        case '^':
            return pow(num1, num2);
        case 's':
            return sqrt(num1);
        default:
            printf("Error: Unknown operator %c\n", operator);
            return 0;
    }
}

void getExpression(char* expression, double* num1, char* operator, double* num2) {
    if (strchr(expression, 's') != NULL) {
        sscanf(expression, "sqrt %lf", num1);
        *operator = 's';
        *num2 = 0; // No second number for square root
    } else {
        sscanf(expression, "%lf %c %lf", num1, operator, num2);
    }
}