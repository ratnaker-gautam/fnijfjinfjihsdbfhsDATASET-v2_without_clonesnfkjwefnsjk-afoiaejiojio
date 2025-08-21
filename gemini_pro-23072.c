//GEMINI-pro DATASET v1.0 Category: Data structures visualization ; Style: Cyberpunk
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

typedef struct node {
    char *data;
    struct node *next;
} node_t;

typedef struct stack {
    node_t *top;
} stack_t;

void stack_init(stack_t *stack) {
    stack->top = NULL;
}

void stack_push(stack_t *stack, char *data) {
    node_t *new_node = malloc(sizeof(node_t));
    new_node->data = data;
    new_node->next = stack->top;
    stack->top = new_node;
}

char *stack_pop(stack_t *stack) {
    if (stack->top == NULL) {
        return NULL;
    }
    char *data = stack->top->data;
    node_t *next_node = stack->top->next;
    free(stack->top);
    stack->top = next_node;
    return data;
}

int main() {
    stack_t stack;
    stack_init(&stack);

    char *input = "Hello, world!";
    char *token;

    token = strtok(input, " ");
    while (token != NULL) {
        stack_push(&stack, token);
        token = strtok(NULL, " ");
    }

    while ((token = stack_pop(&stack)) != NULL) {
        printf("%s ", token);
    }

    printf("\n");

    return 0;
}