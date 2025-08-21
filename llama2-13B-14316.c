//LLAMA2-13B DATASET v1.0 Category: Arithmetic ; Style: dynamic
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <time.h>

#define MAX_OPERATIONS 10
#define MAX_NUMBERS 10

int main() {
    int operations = 0;
    int numbers[MAX_NUMBERS];
    char operation;

    // Initialize numbers and operation
    for (int i = 0; i < MAX_NUMBERS; i++) {
        numbers[i] = rand() % 100;
    }
    operation = '+';

    // Dynamic memory allocation for operation stack
    char **operation_stack = calloc(MAX_OPERATIONS, sizeof(char *));
    for (int i = 0; i < MAX_OPERATIONS; i++) {
        operation_stack[i] = malloc(sizeof(char) * 2);
    }

    // Main loop
    while (operations < MAX_OPERATIONS) {
        // Read operation from user
        printf("Enter an operation (+, -, *, /, or ^): ");
        scanf("%c", &operation);

        // Push operation onto stack
        operation_stack[operations] = malloc(sizeof(char) * 2);
        strcpy(operation_stack[operations], &operation);
        operations++;

        // Read two numbers from user
        for (int i = 0; i < 2; i++) {
            printf("Enter a number: ");
            scanf("%d", &numbers[i]);
        }

        // Perform operation
        switch (operation) {
            case '+':
                numbers[0] += numbers[1];
                break;
            case '-':
                numbers[0] -= numbers[1];
                break;
            case '*':
                numbers[0] *= numbers[1];
                break;
            case '/':
                numbers[0] /= numbers[1];
                break;
            case '^':
                numbers[0] = pow(numbers[0], numbers[1]);
                break;
            default:
                break;
        }

        // Pop operation from stack
        operation_stack[operations - 1] = realloc(operation_stack[operations - 1], sizeof(char) * 1);
        operations--;
    }

    // Print results
    for (int i = 0; i < MAX_NUMBERS; i++) {
        printf("%d", numbers[i]);
    }

    // Free memory
    for (int i = 0; i < MAX_OPERATIONS; i++) {
        free(operation_stack[i]);
    }
    free(operation_stack);

    return 0;
}