//Gemma-7B DATASET v1.0 Category: Scientific Calculator Implementation ; Style: modular
#include <stdio.h>
#include <stdlib.h>
#include <math.h>

// Define a structure to store calculator operations
typedef struct Calculator {
    char operation;
    double operand1;
    double operand2;
    double result;
} Calculator;

// Function to perform calculator operations
double performOperation(Calculator *calc) {
    switch (calc->operation) {
        case '+':
            calc->result = calc->operand1 + calc->operand2;
            break;
        case '-':
            calc->result = calc->operand1 - calc->operand2;
            break;
        case '*':
            calc->result = calc->operand1 * calc->operand2;
            break;
        case '/':
            if (calc->operand2 == 0) {
                printf("Error: division by zero is not allowed");
                return -1;
            }
            calc->result = calc->operand1 / calc->operand2;
            break;
        case '^':
            calc->result = pow(calc->operand1, calc->operand2);
            break;
        default:
            printf("Error: invalid operation");
            return -1;
    }

    return calc->result;
}

int main() {
    Calculator calc;

    // Get the operation, operand1, and operand2 from the user
    printf("Enter the operation (+, -, *, /, ^): ");
    scanf("%c", &calc.operation);

    printf("Enter the first operand: ");
    scanf("%lf", &calc.operand1);

    printf("Enter the second operand: ");
    scanf("%lf", &calc.operand2);

    // Perform the operation
    double result = performOperation(&calc);

    // Display the result
    if (result != -1) {
        printf("The result is: %.2lf\n", result);
    }

    return 0;
}