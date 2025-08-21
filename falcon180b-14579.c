//Falcon-180B DATASET v1.0 Category: Error handling ; Style: safe
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_SIZE 100

// Function prototypes
void push(char **stack, int *top, char element);
char pop(char **stack, int *top);
int is_empty(char **stack, int top);
int is_full(char **stack, int top);
int main() {
    char *stack = NULL;
    int top = -1;

    // Initialize stack
    stack = (char *)malloc(MAX_SIZE * sizeof(char));
    if (stack == NULL) {
        printf("Error: Stack initialization failed!\n");
        return 1;
    }

    // Perform stack operations
    push(&stack, &top, 'A');
    push(&stack, &top, 'B');
    push(&stack, &top, 'C');
    printf("Stack elements: ");
    while (!is_empty(&stack, top)) {
        printf("%c ", pop(&stack, &top));
    }
    printf("\n");

    // Free memory
    free(stack);
    stack = NULL;
    top = -1;

    return 0;
}

// Push an element onto the stack
void push(char **stack, int *top, char element) {
    if (is_full(*stack, *top)) {
        printf("Error: Stack overflow!\n");
        return;
    }
    (*top)++;
    (*stack)[*top] = element;
}

// Pop an element from the stack
char pop(char **stack, int *top) {
    if (is_empty(*stack, *top)) {
        printf("Error: Stack underflow!\n");
        return '\0';
    }
    char element = (*stack)[*top];
    (*top)--;
    return element;
}

// Check if the stack is empty
int is_empty(char **stack, int top) {
    return (top == -1);
}

// Check if the stack is full
int is_full(char **stack, int top) {
    return (top == MAX_SIZE - 1);
}