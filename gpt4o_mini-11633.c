//GPT-4o-mini DATASET v1.0 Category: Scientific Calculator Implementation ; Style: introspective
#include <stdio.h>
#include <stdlib.h>
#include <math.h>

typedef struct {
    double (*operation)(double, double);
    char *symbol;
    char *description;
} Operation;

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
        printf("Error: Division by zero.\n");
        return 0; // Return 0, but ideally should handle more gracefully
    }
}

double power(double a, double b) {
    return pow(a, b);
}

double square_root(double a, double b) {
    if (a >= 0) {
        return sqrt(a);
    } else {
        printf("Error: Square root of a negative number.\n");
        return 0; // Handle gracefully here as well
    }
}

void displayOperations(Operation *ops, int count) {
    printf("Available operations:\n");
    for (int i = 0; i < count; i++) {
        printf(" %d: %s - %s\n", i + 1, ops[i].symbol, ops[i].description);
    }
    printf("Choose an operation or enter 0 to exit: ");
}

int main() {
    Operation operations[] = {
        {add, "+", "Addition"},
        {subtract, "-", "Subtraction"},
        {multiply, "*", "Multiplication"},
        {divide, "/", "Division"},
        {power, "^", "Power"},
        {square_root, "√", "Square Root"}
    };

    int opCount = sizeof(operations) / sizeof(Operation);
    double num1, num2;
    int choice;

    while (1) {
        displayOperations(operations, opCount);
        scanf("%d", &choice);

        if (choice == 0) {
            printf("Exiting the calculator.\n");
            break;
        }

        if (choice < 1 || choice > opCount) {
            printf("Invalid choice. Please try again.\n");
            continue;
        }

        printf("Enter first number: ");
        scanf("%lf", &num1);

        if (choice == 6) {
            // Square root only needs one number
            num2 = 0; // Not used but required for the function
        } else {
            printf("Enter second number: ");
            scanf("%lf", &num2);
        }

        double result = operations[choice - 1].operation(num1, num2);
        printf("Result: %.2f\n", result);
    }
    
    return 0;
}