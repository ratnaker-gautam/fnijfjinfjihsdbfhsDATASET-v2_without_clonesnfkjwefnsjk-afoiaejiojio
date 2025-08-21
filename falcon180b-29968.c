//Falcon-180B DATASET v1.0 Category: Arithmetic ; Style: configurable
#include <stdio.h>

#define NUM_ARITHMETIC_OPERATIONS 5
#define NUM_OPERANDS 3

int main() {
    int operands[NUM_OPERANDS];
    char arithmetic_operations[NUM_ARITHMETIC_OPERATIONS][10] = {"+", "-", "*", "/", "^"};
    int operation_index;
    int result;

    // Initialize operands with random values
    for (int i = 0; i < NUM_OPERANDS; i++) {
        operands[i] = rand() % 100;
    }

    printf("Enter the index of the arithmetic operation to perform:\n");
    scanf("%d", &operation_index);

    switch (operation_index) {
        case 0: // Addition
            result = operands[0] + operands[1];
            printf("Result: %d\n", result);
            break;
        case 1: // Subtraction
            result = operands[0] - operands[1];
            printf("Result: %d\n", result);
            break;
        case 2: // Multiplication
            result = operands[0] * operands[1];
            printf("Result: %d\n", result);
            break;
        case 3: // Division
            if (operands[1] == 0) {
                printf("Error: Division by zero\n");
            } else {
                result = operands[0] / operands[1];
                printf("Result: %d\n", result);
            }
            break;
        case 4: // Exponentiation
            result = pow(operands[0], operands[1]);
            printf("Result: %d\n", result);
            break;
        default:
            printf("Invalid operation index\n");
            break;
    }

    return 0;
}