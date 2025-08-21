//LLAMA2-13B DATASET v1.0 Category: Arithmetic ; Style: synchronous
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <time.h>

#define MAX_OPERATIONS 10
#define MAX_NUMBERS 10

// Structure to hold the numbers and operations
typedef struct {
    int numbers[MAX_NUMBERS];
    char operations[MAX_OPERATIONS];
} arithmetic_context_t;

// Function to perform an arithmetic operation
void perform_operation(arithmetic_context_t *context, char operation) {
    int i, j;
    int result;

    // Check if the operation is valid
    if (operation < '0' || operation > '9') {
        printf("Invalid operation!\n");
        return;
    }

    // Get the two numbers to be operated
    for (i = 0; i < MAX_NUMBERS; i++) {
        if (context->operations[i] == '+') {
            context->numbers[i] = get_number(stdin);
        } else if (context->operations[i] == '-') {
            context->numbers[i] = get_number(stdin);
            context->numbers[i] = -context->numbers[i];
        } else if (context->operations[i] == '*') {
            context->numbers[i] = get_number(stdin);
            context->numbers[i] = multiply(context->numbers[i], context->numbers[i - 1]);
        } else if (context->operations[i] == '/') {
            context->numbers[i] = get_number(stdin);
            context->numbers[i] = divide(context->numbers[i], context->numbers[i - 1]);
        }
    }

    // Perform the operation
    switch (operation) {
        case '+':
            result = context->numbers[0] + context->numbers[1];
            break;
        case '-':
            result = context->numbers[0] - context->numbers[1];
            break;
        case '*':
            result = context->numbers[0] * context->numbers[1];
            break;
        case '/':
            result = context->numbers[0] / context->numbers[1];
            break;
        default:
            printf("Invalid operation!\n");
            return;
    }

    // Print the result
    printf("Result: %d\n", result);
}

// Function to get a number from the user
int get_number(FILE *stdin) {
    int number;

    printf("Enter a number: ");
    fscanf(stdin, "%d", &number);

    return number;
}

// Function to multiply two numbers
int multiply(int a, int b) {
    int result = a * b;

    return result;
}

// Function to divide two numbers
int divide(int a, int b) {
    if (b == 0) {
        printf("Division by zero!\n");
        return -1;
    }

    int result = a / b;

    return result;
}

int main() {
    arithmetic_context_t context;

    // Initialize the context
    for (int i = 0; i < MAX_OPERATIONS; i++) {
        context.operations[i] = ' ';
    }

    for (int i = 0; i < MAX_NUMBERS; i++) {
        context.numbers[i] = 0;
    }

    // Perform operations
    while (1) {
        char operation;

        printf("Enter an operation (+, -, *, /): ");
        scanf("%c", &operation);

        perform_operation(&context, operation);
    }

    return 0;
}