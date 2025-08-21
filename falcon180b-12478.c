//Falcon-180B DATASET v1.0 Category: Arithmetic ; Style: rigorous
#include <stdio.h>
#include <stdlib.h>
#include <math.h>
#include <time.h>

#define MAX_NUM_DIGITS 1000

int main() {
    int num_digits;
    int num_operations;
    int num_operands;
    int i;
    int j;
    int k;
    int l;
    int m;
    int n;
    int operand1;
    int operand2;
    int result;
    char operator;
    time_t start_time;
    time_t end_time;
    double elapsed_time;

    // Get number of digits for operands
    printf("Enter number of digits for operands: ");
    scanf("%d", &num_digits);

    // Get number of operations
    printf("Enter number of operations: ");
    scanf("%d", &num_operations);

    // Get number of operands
    printf("Enter number of operands: ");
    scanf("%d", &num_operands);

    // Generate random operands
    int *operands = malloc(num_operands * sizeof(int));
    for (i = 0; i < num_operands; i++) {
        operands[i] = rand() % (int)pow(10, num_digits) + 1;
    }

    // Perform arithmetic operations
    for (i = 0; i < num_operations; i++) {
        printf("Enter operator (+, -, *, /): ");
        scanf(" %c", &operator);

        printf("Enter two operands: ");
        scanf("%d %d", &operand1, &operand2);

        switch (operator) {
            case '+':
                result = operand1 + operand2;
                break;
            case '-':
                result = operand1 - operand2;
                break;
            case '*':
                result = operand1 * operand2;
                break;
            case '/':
                if (operand2 == 0) {
                    printf("Error: Division by zero\n");
                    continue;
                }
                result = operand1 / operand2;
                break;
            default:
                printf("Error: Invalid operator\n");
                continue;
        }

        printf("Result: %d\n", result);
    }

    // Free memory
    free(operands);

    return 0;
}