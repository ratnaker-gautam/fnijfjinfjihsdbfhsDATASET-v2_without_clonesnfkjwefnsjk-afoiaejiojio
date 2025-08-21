//MISTRAL-7B DATASET v1.0 Category: Error handling ; Style: enthusiastic
#include <stdio.h>
#include <stdlib.h>

#define SUCCESS 0
#define ERROR_INVALID_INPUT -1
#define ERROR_DIVISION_BY_ZERO -2
#define ERROR_MEMORY_ALLOCATION -3

typedef struct {
    int num1;
    int num2;
    char operation;
} CalculatorInput;

void print_error_and_exit(int error_code) {
    switch (error_code) {
        case ERROR_INVALID_INPUT:
            printf("Error: Invalid input. Please check your numbers and operation symbol.\n");
            break;
        case ERROR_DIVISION_BY_ZERO:
            printf("Error: Division by zero is not allowed.\n");
            break;
        case ERROR_MEMORY_ALLOCATION:
            printf("Error: Could not allocate memory. Please try again later.\n");
            break;
        default:
            printf("Error: Unknown error occurred. Please contact the support team.\n");
            break;
    }
    exit(error_code);
}

CalculatorInput read_input() {
    CalculatorInput input;
    scanf("%d%c%d%c", &input.num1, &input.operation, &input.num2);

    if (input.operation != '+' && input.operation != '-' && input.operation != '*' && input.operation != '/') {
        print_error_and_exit(ERROR_INVALID_INPUT);
    }

    return input;
}

int main() {
    CalculatorInput input;
    int result;

    printf("Enter the numbers and operation symbol (e.g. 5 4 +):\n");
    input = read_input();

    if (input.num1 == 0 && input.operation == '/') {
        print_error_and_exit(ERROR_DIVISION_BY_ZERO);
    }

    int *num_ptr1 = malloc(sizeof(int));
    int *num_ptr2 = malloc(sizeof(int));

    if (num_ptr1 == NULL || num_ptr2 == NULL) {
        print_error_and_exit(ERROR_MEMORY_ALLOCATION);
    }

    *num_ptr1 = input.num1;
    *num_ptr2 = input.num2;

    switch (input.operation) {
        case '+':
            result = *num_ptr1 + *num_ptr2;
            break;
        case '-':
            result = *num_ptr1 - *num_ptr2;
            break;
        case '*':
            result = *num_ptr1 * *num_ptr2;
            break;
        case '/':
            if (*num_ptr2 == 0) {
                print_error_and_exit(ERROR_DIVISION_BY_ZERO);
            }
            result = *num_ptr1 / *num_ptr2;
            break;
    }

    free(num_ptr1);
    free(num_ptr2);

    printf("Result: %d\n", result);

    return SUCCESS;
}