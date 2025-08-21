//Falcon-180B DATASET v1.0 Category: Educational ; Style: portable
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_SIZE 1000 // Maximum size of the stack

typedef struct {
    char* data; // Pointer to the data
    int size; // Size of the data
} Stack;

Stack* create_stack() {
    Stack* new_stack = (Stack*)malloc(sizeof(Stack));
    new_stack->data = (char*)malloc(MAX_SIZE * sizeof(char));
    new_stack->size = 0;
    return new_stack;
}

void push(Stack* stack, char* data) {
    if (stack->size >= MAX_SIZE) {
        printf("Stack is full. Cannot push %s\n", data);
        return;
    }
    strcat(stack->data, data);
    stack->size += strlen(data);
}

char* pop(Stack* stack) {
    if (stack->size == 0) {
        printf("Stack is empty. Cannot pop\n");
        return NULL;
    }
    char* popped_data = (char*)malloc((stack->size - 1) * sizeof(char));
    strncpy(popped_data, stack->data, stack->size - 1);
    stack->size--;
    return popped_data;
}

void print_stack(Stack* stack) {
    printf("Stack: %s\n", stack->data);
}

int main() {
    Stack* my_stack = create_stack();

    push(my_stack, "Hello");
    push(my_stack, "World");
    push(my_stack, "!");

    print_stack(my_stack);

    char* popped_data = pop(my_stack);
    printf("Popped data: %s\n", popped_data);

    free(popped_data);
    free(my_stack->data);
    free(my_stack);

    return 0;
}