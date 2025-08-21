//GEMINI-pro DATASET v1.0 Category: Educational ; Style: expert-level
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_STR_LEN 1024

typedef struct node {
    char *data;
    struct node *next;
} node_t;

typedef struct stack {
    node_t *head;
    int size;
} stack_t;

stack_t *stack_new() {
    stack_t *stack = malloc(sizeof(stack_t));
    if (stack == NULL) {
        return NULL;
    }
    stack->head = NULL;
    stack->size = 0;
    return stack;
}

int stack_push(stack_t *stack, char *data) {
    node_t *new_node = malloc(sizeof(node_t));
    if (new_node == NULL) {
        return -1;
    }
    new_node->data = strdup(data);
    new_node->next = stack->head;
    stack->head = new_node;
    stack->size++;
    return 0;
}

char *stack_pop(stack_t *stack) {
    if (stack->size == 0) {
        return NULL;
    }
    node_t *temp = stack->head;
    stack->head = stack->head->next;
    char *data = strdup(temp->data);
    free(temp);
    stack->size--;
    return data;
}

int stack_is_empty(stack_t *stack) {
    return stack->size == 0;
}

void stack_free(stack_t *stack) {
    while (!stack_is_empty(stack)) {
        free(stack_pop(stack));
    }
    free(stack);
}

int main() {
    stack_t *stack = stack_new();
    if (stack == NULL) {
        return EXIT_FAILURE;
    }

    // Push some strings onto the stack
    stack_push(stack, "Hello");
    stack_push(stack, "World");
    stack_push(stack, "!");

    // Pop the strings from the stack and print them
    while (!stack_is_empty(stack)) {
        printf("%s\n", stack_pop(stack));
    }

    // Free the stack
    stack_free(stack);

    return EXIT_SUCCESS;
}