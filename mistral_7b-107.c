//MISTRAL-7B DATASET v1.0 Category: Graph representation ; Style: Donald Knuth
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>

#define MAX_STACK_SIZE 128
#define MAX_EXPRESSION_LENGTH 1024

typedef struct stack_tag {
    int data[MAX_STACK_SIZE];
    size_t top;
} stack;

void push(stack *s, int value) {
    if (s->top >= MAX_STACK_SIZE) {
        fprintf(stderr, "Stack Overflow!\n");
        exit(EXIT_FAILURE);
    }
    s->data[s->top++] = value;
}

int pop(stack *s) {
    if (s->top <= 0) {
        fprintf(stderr, "Stack Underflow!\n");
        exit(EXIT_FAILURE);
    }
    return s->data[--s->top];
}

void trim_whitespace(char *str) {
    size_t len = strlen(str);
    for (size_t i = len; i > 0 && isspace(str[i - 1]); --i) {
        str[i] = '\0';
    }
}

int evaluate_postfix_expression(const char *expression) {
    stack s = {0};

    char *token = strtok(strdup(expression), " ");
    while (token != NULL) {
        trim_whitespace(token);

        if (isdigit(*token)) {
            push(&s, atoi(token));
        } else if (strcmp(token, "+") == 0) {
            int right = pop(&s);
            int left = pop(&s);
            push(&s, left + right);
        } else if (strcmp(token, "-") == 0) {
            int right = pop(&s);
            int left = pop(&s);
            push(&s, left - right);
        } else if (strcmp(token, "*") == 0) {
            int right = pop(&s);
            int left = pop(&s);
            push(&s, left * right);
        } else if (strcmp(token, "/") == 0) {
            int right = pop(&s);
            int left = pop(&s);
            push(&s, left / right);
        } else {
            fprintf(stderr, "Invalid token: %s\n", token);
            exit(EXIT_FAILURE);
        }

        token = strtok(NULL, " ");
    }

    return pop(&s);
}

int main(void) {
    const char *expression = "3 4 5 * 6 * +";
    int result = evaluate_postfix_expression(expression);

    printf("Result: %d\n", result);

    return EXIT_SUCCESS;
}