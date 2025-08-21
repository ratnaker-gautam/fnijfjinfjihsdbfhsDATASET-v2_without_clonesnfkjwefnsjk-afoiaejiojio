//MISTRAL-7B DATASET v1.0 Category: Memory management ; Style: synchronous
#include <stdio.h>
#include <stdlib.h>

#define MAX_SIZE 10

// Dynamic memory allocation function with error handling
void* my_malloc(size_t size) {
    void* ptr;

    if (size == 0) {
        fprintf(stderr, "Invalid size\n");
        return NULL;
    }

    ptr = malloc(size);

    if (ptr == NULL) {
        fprintf(stderr, "Memory allocation failed\n");
        return NULL;
    }

    return ptr;
}

// Stack structure definition
typedef struct Stack {
    int top;
    int capacity;
    int* array;
} Stack;

// Stack creation function
Stack* create_stack() {
    Stack* stack = (Stack*) my_malloc(sizeof(Stack));

    if (stack == NULL) {
        fprintf(stderr, "Memory allocation failed\n");
        return NULL;
    }

    stack->capacity = MAX_SIZE;
    stack->top = -1;
    stack->array = (int*) my_malloc(stack->capacity * sizeof(int));

    if (stack->array == NULL) {
        fprintf(stderr, "Memory allocation failed\n");
        free(stack);
        return NULL;
    }

    return stack;
}

// Stack push function
void push(Stack* stack, int item) {
    if (stack->top >= stack->capacity - 1) {
        fprintf(stderr, "Stack overflow\n");
        return;
    }

    stack->array[++stack->top] = item;
}

// Stack pop function
int pop(Stack* stack) {
    if (stack->top < 0) {
        fprintf(stderr, "Stack underflow\n");
        return -1;
    }

    return stack->array[stack->top--];
}

// Stack destruction function
void destroy_stack(Stack* stack) {
    free(stack->array);
    free(stack);
}

// Main function
int main() {
    Stack* stack = create_stack();

    if (stack == NULL) {
        fprintf(stderr, "Stack creation failed\n");
        return 1;
    }

    push(stack, 5);
    push(stack, 10);
    push(stack, 15);

    printf("Top element: %d\n", pop(stack));
    printf("Top element: %d\n", pop(stack));
    printf("Top element: %d\n", pop(stack));

    destroy_stack(stack);

    return 0;
}