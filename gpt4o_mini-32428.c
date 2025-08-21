//GPT-4o-mini DATASET v1.0 Category: Syntax parsing ; Style: calm
#include <stdio.h>
#include <stdlib.h>
#include <ctype.h>
#include <string.h>

#define MAX_EXPR_LEN 256
#define MAX_STACK_SIZE 100

typedef struct {
    char operators[MAX_STACK_SIZE];
    int top;
} OperatorStack;

typedef struct {
    double operands[MAX_STACK_SIZE];
    int top;
} OperandStack;

void initOperatorStack(OperatorStack *stack) {
    stack->top = -1;
}

void initOperandStack(OperandStack *stack) {
    stack->top = -1;
}

int isOperator(char ch) {
    return (ch == '+' || ch == '-' || ch == '*' || ch == '/');
}

int precedence(char op) {
    if (op == '+' || op == '-') return 1;
    if (op == '*' || op == '/') return 2;
    return 0;
}

void pushOperator(OperatorStack *stack, char op) {
    if (stack->top < MAX_STACK_SIZE - 1) {
        stack->operators[++stack->top] = op;
    } else {
        printf("Operator stack overflow\n");
    }
}

char popOperator(OperatorStack *stack) {
    if (stack->top >= 0) {
        return stack->operators[stack->top--];
    }
    return 0; // indicates stack is empty
}

void pushOperand(OperandStack *stack, double value) {
    if (stack->top < MAX_STACK_SIZE - 1) {
        stack->operands[++stack->top] = value;
    } else {
        printf("Operand stack overflow\n");
    }
}

double popOperand(OperandStack *stack) {
    if (stack->top >= 0) {
        return stack->operands[stack->top--];
    }
    return 0; // indicates stack is empty
}

double applyOperator(double a, double b, char op) {
    switch (op) {
        case '+': return a + b;
        case '-': return a - b;
        case '*': return a * b;
        case '/': 
            if (b != 0) return a / b;
            printf("Error: Division by zero\n");
            exit(EXIT_FAILURE);
        default: return 0;
    }
}

void processStacks(OperatorStack *opStack, OperandStack *numStack) {
    char op = popOperator(opStack);
    double b = popOperand(numStack);
    double a = popOperand(numStack);
    double result = applyOperator(a, b, op);
    pushOperand(numStack, result);
}

void parseExpression(char *expression) {
    OperatorStack opStack;
    OperandStack numStack;
    initOperatorStack(&opStack);
    initOperandStack(&numStack);

    char *token = strtok(expression, " ");
    while (token != NULL) {
        if (isdigit(token[0]) || (token[0] == '-' && isdigit(token[1]))) {
            pushOperand(&numStack, atof(token));
        } else if (isOperator(token[0])) {
            while (opStack.top != -1 && precedence(opStack.operators[opStack.top]) >= precedence(token[0])) {
                processStacks(&opStack, &numStack);
            }
            pushOperator(&opStack, token[0]);
        } else {
            printf("Error: Invalid token '%s'\n", token);
            return;
        }
        token = strtok(NULL, " ");
    }

    while (opStack.top != -1) {
        processStacks(&opStack, &numStack);
    }

    if (numStack.top == 0) {
        printf("Result: %.2f\n", popOperand(&numStack));
    } else {
        printf("Error: Invalid expression\n");
    }
}

int main() {
    char expression[MAX_EXPR_LEN];

    printf("Enter an expression (e.g. 3 + 4 * 2 - 1): ");
    fgets(expression, MAX_EXPR_LEN, stdin);
    expression[strcspn(expression, "\n")] = 0; // Remove newline character
    
    parseExpression(expression);
    return 0;
}