//GPT-4o-mini DATASET v1.0 Category: Syntax parsing ; Style: synchronous
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>

#define MAX_TOKEN_LENGTH 100
#define STACK_SIZE 100

typedef struct {
    char items[STACK_SIZE];
    int top;
} Stack;

void initStack(Stack* s) {
    s->top = -1;
}

int isFull(Stack* s) {
    return s->top == STACK_SIZE - 1;
}

int isEmpty(Stack* s) {
    return s->top == -1;
}

void push(Stack* s, char item) {
    if (!isFull(s)) {
        s->items[++(s->top)] = item;
    } else {
        fprintf(stderr, "Stack overflow\n");
        exit(EXIT_FAILURE);
    }
}

char pop(Stack* s) {
    if (!isEmpty(s)) {
        return s->items[(s->top)--];
    } else {
        fprintf(stderr, "Stack underflow\n");
        exit(EXIT_FAILURE);
    }
}

char peek(Stack* s) {
    if (!isEmpty(s)) {
        return s->items[s->top];
    } else {
        return '\0';
    }
}

int isOperator(char c) {
    return c == '+' || c == '-' || c == '*' || c == '/';
}

int precedence(char op) {
    switch (op) {
        case '+':
        case '-':
            return 1;
        case '*':
        case '/':
            return 2;
        default:
            return 0;
    }
}

void parseExpression(char* expression) {
    Stack operatorStack;
    initStack(&operatorStack);
    char output[MAX_TOKEN_LENGTH];
    int outputIndex = 0;

    for (int i = 0; i < strlen(expression); i++) {
        char token = expression[i];

        if (isspace(token)) {
            continue; // Skip whitespace
        }

        if (isdigit(token)) {
            output[outputIndex++] = token; // Add operand to output
        } else if (token == '(') {
            push(&operatorStack, token);
        } else if (token == ')') {
            while (!isEmpty(&operatorStack) && peek(&operatorStack) != '(') {
                output[outputIndex++] = pop(&operatorStack);
            }
            pop(&operatorStack); // Remove '('
        } else if (isOperator(token)) {
            while (!isEmpty(&operatorStack) && precedence(peek(&operatorStack)) >= precedence(token)) {
                output[outputIndex++] = pop(&operatorStack);
            }
            push(&operatorStack, token);
        } else {
            fprintf(stderr, "Unexpected character: %c\n", token);
            exit(EXIT_FAILURE);
        }
    }

    // Pop all the operators from the stack
    while (!isEmpty(&operatorStack)) {
        output[outputIndex++] = pop(&operatorStack);
    }
    output[outputIndex] = '\0'; // Null-terminate the output string

    printf("Postfix Expression: %s\n", output);
}

int main() {
    char expression[MAX_TOKEN_LENGTH];

    printf("Enter a mathematical expression in infix notation: ");
    fgets(expression, MAX_TOKEN_LENGTH, stdin);

    // Remove the newline character from the end
    size_t len = strlen(expression);
    if (len > 0 && expression[len - 1] == '\n') {
        expression[len - 1] = '\0';
    }

    parseExpression(expression);

    return 0;
}