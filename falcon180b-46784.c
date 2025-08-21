//Falcon-180B DATASET v1.0 Category: Arithmetic ; Style: Cyberpunk
#include <stdio.h>
#include <stdlib.h>
#include <time.h>
#include <unistd.h>
#include <string.h>
#include <math.h>

#define MAX_OPERANDS 10

// Function prototypes
int perform_operation(char operation, int operands[MAX_OPERANDS]);
int evaluate_expression(char expression[MAX_OPERANDS]);

int main() {
    char expression[MAX_OPERANDS];
    int operands[MAX_OPERANDS];
    int num_operands = 0;
    int result;

    // Seed the random number generator
    srand(time(NULL));

    // Generate a random expression
    for (int i = 0; i < MAX_OPERANDS; i++) {
        char operand = rand() % 10 + '0';
        expression[i] = operand;
        operands[i] = operand - '0';
    }

    // Add a random operator
    char operator = rand() % 4;
    expression[MAX_OPERANDS - 1] = operator;

    printf("Expression: %s\n", expression);

    // Evaluate the expression
    result = evaluate_expression(expression);

    printf("Result: %d\n", result);

    return 0;
}

// Performs the specified operation on the given operands
int perform_operation(char operation, int operands[MAX_OPERANDS]) {
    int result = 0;

    switch (operation) {
        case '+':
            result = operands[0] + operands[1];
            break;
        case '-':
            result = operands[0] - operands[1];
            break;
        case '*':
            result = operands[0] * operands[1];
            break;
        case '/':
            if (operands[1] == 0) {
                printf("Error: Division by zero\n");
                exit(1);
            }
            result = operands[0] / operands[1];
            break;
        default:
            printf("Error: Invalid operation\n");
            exit(1);
    }

    return result;
}

// Evaluates the given expression and returns the result
int evaluate_expression(char expression[MAX_OPERANDS]) {
    int result = 0;
    char *token = strtok(expression, "+-*/");

    while (token!= NULL) {
        int operand = atoi(token);
        char operator = *(token + strlen(token) - 1);

        result = perform_operation(operator, &operand);

        token = strtok(NULL, "+-*/");
    }

    return result;
}