//GPT-4o-mini DATASET v1.0 Category: Math exercise ; Style: multivariable
#include <stdio.h>
#include <math.h>
#include <stdlib.h>

#define PI 3.14159265
#define MAX_FUNCTIONS 5

typedef struct {
    char name[50];
    double (*func)(double, double);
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
    if (b == 0) {
        printf("Error: Division by zero!\n");
        return NAN;
    }
    return a / b;
}

double power(double a, double b) {
    return pow(a, b);
}

void printMenu(Operation ops[], int size) {
    printf("Select an operation:\n");
    for (int i = 0; i < size; i++) {
        printf("%d. %s\n", i + 1, ops[i].name);
    }
    printf("Enter your choice (1-%d): ", size);
}

int main() {
    Operation operations[MAX_FUNCTIONS] = {
        {"Addition", add},
        {"Subtraction", subtract},
        {"Multiplication", multiply},
        {"Division", divide},
        {"Power", power}
    };
    
    int choice;
    double num1, num2;

    while(1) {
        printMenu(operations, MAX_FUNCTIONS);
        scanf("%d", &choice);

        if(choice < 1 || choice > MAX_FUNCTIONS) {
            printf("Invalid choice! Please choose again.\n");
            continue;
        }

        printf("Enter first number: ");
        scanf("%lf", &num1);
        printf("Enter second number: ");
        scanf("%lf", &num2);

        double result = operations[choice - 1].func(num1, num2);
        
        if (!isnan(result)) {
            printf("Result of %s: %.2lf\n", operations[choice - 1].name, result);
        }
        
        char cont;
        printf("Do you want to perform another operation? (y/n): ");
        scanf(" %c", &cont);
        if (cont != 'y' && cont != 'Y') {
            break;
        }
    }

    printf("Thank you for using the Multivariable Math Operations Program!\n");
    
    return 0;
}