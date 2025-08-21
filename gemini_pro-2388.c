//GEMINI-pro DATASET v1.0 Category: Scientific Calculator Implementation ; Style: genius
#include <stdio.h>
#include <stdlib.h>
#include <math.h>

#define MAX_STACK_SIZE 100

typedef struct {
    double data[MAX_STACK_SIZE];
    int top;
} Stack;

void push(Stack *stack, double value) {
    if (stack->top == MAX_STACK_SIZE) {
        printf("Error: stack overflow\n");
        exit(1);
    }
    stack->data[stack->top++] = value;
}

double pop(Stack *stack) {
    if (stack->top == 0) {
        printf("Error: stack underflow\n");
        exit(1);
    }
    return stack->data[--stack->top];
}

double peek(Stack *stack) {
    if (stack->top == 0) {
        printf("Error: stack underflow\n");
        exit(1);
    }
    return stack->data[stack->top - 1];
}

int main() {
    Stack stack;
    stack.top = 0;

    char input[100];
    while (1) {
        printf("> ");
        fgets(input, 100, stdin);

        if (strcmp(input, "exit\n") == 0) {
            break;
        }

        double operand1, operand2;
        switch (input[0]) {
            case '+':
                operand2 = pop(&stack);
                operand1 = pop(&stack);
                push(&stack, operand1 + operand2);
                break;
            case '-':
                operand2 = pop(&stack);
                operand1 = pop(&stack);
                push(&stack, operand1 - operand2);
                break;
            case '*':
                operand2 = pop(&stack);
                operand1 = pop(&stack);
                push(&stack, operand1 * operand2);
                break;
            case '/':
                operand2 = pop(&stack);
                operand1 = pop(&stack);
                push(&stack, operand1 / operand2);
                break;
            case '^':
                operand2 = pop(&stack);
                operand1 = pop(&stack);
                push(&stack, pow(operand1, operand2));
                break;
            case 's':
                operand1 = pop(&stack);
                push(&stack, sin(operand1));
                break;
            case 'c':
                operand1 = pop(&stack);
                push(&stack, cos(operand1));
                break;
            case 't':
                operand1 = pop(&stack);
                push(&stack, tan(operand1));
                break;
            case 'l':
                operand1 = pop(&stack);
                push(&stack, log(operand1));
                break;
            case 'e':
                push(&stack, M_E);
                break;
            case 'p':
                push(&stack, M_PI);
                break;
            case 'd':
                printf("%f\n", peek(&stack));
                break;
            default:
                push(&stack, atof(input));
                break;
        }
    }
    return 0;
}