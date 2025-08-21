//LLAMA2-13B DATASET v1.0 Category: Arithmetic ; Style: peaceful
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <time.h>

#define MAX_NUM 100
#define MAX_OPERATIONS 10

// Define a struct to represent a number
typedef struct {
    int value;
    char operator;
} number_t;

// Define an array to store the numbers and operations
number_t numbers[MAX_NUM];
char operations[MAX_OPERATIONS];

// Function to print the numbers and operations in a peaceful style
void print_numbers(void) {
    int i, j;
    for (i = 0; i < MAX_NUM; i++) {
        if (numbers[i].value != 0) {
            printf("%c%d", numbers[i].operator, numbers[i].value);
            if (i < MAX_NUM - 1) {
                printf(" ");
            }
        }
    }
}

// Function to perform the arithmetic operations
void perform_operations(void) {
    int i, j, k;
    for (i = 0; i < MAX_OPERATIONS; i++) {
        // Get the current operation and its operands
        char op = operations[i];
        int a = atoi(numbers[i * 2].value);
        int b = atoi(numbers[i * 2 + 1].value);

        // Perform the operation
        switch (op) {
            case '+':
                numbers[i * 2].value = a + b;
                break;
            case '-':
                numbers[i * 2].value = a - b;
                break;
            case '*':
                numbers[i * 2].value = a * b;
                break;
            case '/':
                numbers[i * 2].value = a / b;
                break;
            default:
                break;
        }
    }
}

// Main function
int main(void) {
    // Initialize the numbers and operations
    for (int i = 0; i < MAX_NUM; i++) {
        numbers[i].value = 0;
        numbers[i].operator = '\0';
    }
    for (int i = 0; i < MAX_OPERATIONS; i++) {
        operations[i] = '\0';
    }

    // Get the numbers and operations from the user
    for (int i = 0; i < MAX_NUM; i++) {
        printf("Enter a number: ");
        scanf("%d", &numbers[i].value);
        printf("Enter an operation (+, -, *, /): ");
        scanf(" %c", &numbers[i].operator);
    }

    // Perform the operations
    perform_operations();

    // Print the results
    print_numbers();

    return 0;
}