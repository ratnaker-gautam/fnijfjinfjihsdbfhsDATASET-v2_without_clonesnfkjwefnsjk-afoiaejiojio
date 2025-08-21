//MISTRAL-7B DATASET v1.0 Category: Scientific Calculator Implementation ; Style: all-encompassing
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <math.h>

#define MAX_OPERANDS 10
#define MAX_EXPRESSION_LENGTH 100

typedef struct {
    double value;
    int index;
} Operand;

typedef struct {
    Operand operands[MAX_OPERANDS];
    int top;
} Stack;

void init_stack(Stack *stack) {
    stack->top = -1;
}

void push(Stack *stack, double value) {
    if (stack->top >= MAX_OPERANDS - 1) {
        printf("Stack Overflow\n");
        return;
    }

    stack->operands[++stack->top].value = value;
}

double pop(Stack *stack) {
    if (stack->top < 0) {
        printf("Stack Underflow\n");
        return NAN;
    }

    return stack->operands[stack->top--].value;
}

void swap(Stack *stack, int i, int j) {
    double temp = stack->operands[i].value;
    stack->operands[i].value = stack->operands[j].value;
    stack->operands[j].value = temp;
    stack->operands[i].index = stack->operands[j].index;
    stack->operands[j].index = i;
}

void perform_operation(Stack *stack, char operation) {
    int i = stack->top;
    double b, a;

    b = pop(stack);
    a = pop(stack);

    switch (operation) {
        case '+':
            push(stack, a + b);
            break;
        case '-':
            push(stack, a - b);
            break;
        case '*':
            push(stack, a * b);
            break;
        case '/':
            if (b == 0) {
                printf("Division by Zero\n");
                exit(EXIT_FAILURE);
            }
            push(stack, a / b);
            break;
        case '^':
            push(stack, pow(a, b));
            break;
        case 's':
            swap(stack, i, stack->top + 1);
            break;
        default:
            printf("Invalid Operation\n");
            exit(EXIT_FAILURE);
    }
}

void read_expression(Stack *stack) {
    char expression[MAX_EXPRESSION_LENGTH];
    int i = 0;

    printf("Enter the expression: ");
    fgets(expression, sizeof(expression), stdin);

    expression[strcspn(expression, "\n")] = '\0';

    for (int j = 0; expression[j] != '\0'; j++) {
        if (expression[j] >= '0' && expression[j] <= '9') {
            double number = 0;

            while (expression[j] >= '0' && expression[j] <= '9') {
                number = number * 10 + (expression[j] - '0');
                j++;

                if (expression[j] != ' ') {
                    ungetc(expression[j], stdin);
                    break;
                }
            }

            push(stack, number);
            j--;
        } else {
            if (expression[j] == ' ') {
                continue;
            }

            perform_operation(stack, expression[j]);
        }
    }

    if (stack->top < 0) {
        printf("Invalid Expression\n");
        exit(EXIT_FAILURE);
    }
}

int main() {
    Stack stack;

    init_stack(&stack);
    read_expression(&stack);

    printf("Result: %.2lf\n", pop(&stack));

    return EXIT_SUCCESS;
}