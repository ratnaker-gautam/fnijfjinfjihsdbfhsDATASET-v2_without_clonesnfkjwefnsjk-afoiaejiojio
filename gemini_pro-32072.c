//GEMINI-pro DATASET v1.0 Category: Scientific Calculator Implementation ; Style: invasive
#include <stdio.h>
#include <stdlib.h>
#include <math.h>
#include <string.h>

#define MAX_STACK_SIZE 100

typedef struct {
    double value;
    char *str;
} stack_item;

stack_item stack[MAX_STACK_SIZE];
int stack_top = -1;

void push(double value, char *str) {
    if (stack_top == MAX_STACK_SIZE - 1) {
        fprintf(stderr, "Error: stack overflow\n");
        exit(EXIT_FAILURE);
    }
    stack[++stack_top].value = value;
    stack[stack_top].str = strdup(str);
}

double pop() {
    if (stack_top == -1) {
        fprintf(stderr, "Error: stack underflow\n");
        exit(EXIT_FAILURE);
    }
    double value = stack[stack_top--].value;
    free(stack[stack_top + 1].str);
    return value;
}

double peek() {
    if (stack_top == -1) {
        fprintf(stderr, "Error: stack underflow\n");
        exit(EXIT_FAILURE);
    }
    return stack[stack_top].value;
}

int is_operator(char c) {
    return c == '+' || c == '-' || c == '*' || c == '/' || c == '^';
}

int precedence(char c) {
    switch (c) {
        case '+':
        case '-':
            return 1;
        case '*':
        case '/':
            return 2;
        case '^':
            return 3;
        default:
            return 0;
    }
}

double evaluate(char *expr) {
    char *postfix[MAX_STACK_SIZE];
    int postfix_top = -1;
    char *token = strtok(expr, " ");

    while (token != NULL) {
        if (is_operator(*token)) {
            while (postfix_top >= 0 && precedence(*token) <= precedence(postfix[postfix_top])) {
                push(pop(), postfix[postfix_top--]);
            }
            postfix[++postfix_top] = token;
        } else {
            push(atof(token), token);
        }
        token = strtok(NULL, " ");
    }

    while (postfix_top >= 0) {
        push(pop(), postfix[postfix_top--]);
    }

    return pop();
}

int main() {
    char expr[MAX_STACK_SIZE];

    printf("Enter an expression: ");
    fgets(expr, MAX_STACK_SIZE, stdin);

    double result = evaluate(expr);

    printf("Result: %f\n", result);

    return 0;
}