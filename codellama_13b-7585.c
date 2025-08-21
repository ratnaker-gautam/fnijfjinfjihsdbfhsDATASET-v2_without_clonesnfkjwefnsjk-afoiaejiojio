//Code Llama-13B DATASET v1.0 Category: Scientific Calculator Implementation ; Style: automated
// Scientific Calculator Implementation
#include <stdio.h>
#include <stdlib.h>
#include <math.h>

#define MAX_STACK_SIZE 100
#define MAX_INPUT_SIZE 100

typedef struct {
    char op;
    double num;
} operand_t;

typedef struct {
    operand_t op1;
    operand_t op2;
    operand_t res;
} equation_t;

void push(operand_t* stack, operand_t op) {
    stack[MAX_STACK_SIZE] = op;
}

operand_t pop(operand_t* stack) {
    return stack[MAX_STACK_SIZE - 1];
}

void eval(equation_t* equation) {
    switch (equation->op1.op) {
        case '+':
            equation->res.num = equation->op1.num + equation->op2.num;
            break;
        case '-':
            equation->res.num = equation->op1.num - equation->op2.num;
            break;
        case '*':
            equation->res.num = equation->op1.num * equation->op2.num;
            break;
        case '/':
            equation->res.num = equation->op1.num / equation->op2.num;
            break;
        case '^':
            equation->res.num = pow(equation->op1.num, equation->op2.num);
            break;
        case '%':
            equation->res.num = fmod(equation->op1.num, equation->op2.num);
            break;
        default:
            equation->res.num = 0;
            break;
    }
}

int main() {
    operand_t stack[MAX_STACK_SIZE];
    equation_t equation;
    char input[MAX_INPUT_SIZE];
    char* token;
    int i, j;

    // Initialize the stack
    for (i = 0; i < MAX_STACK_SIZE; i++) {
        stack[i].op = ' ';
        stack[i].num = 0;
    }

    // Read input from the user
    printf("Enter an equation: ");
    fgets(input, MAX_INPUT_SIZE, stdin);

    // Tokenize the input
    token = strtok(input, " ");
    i = 0;
    while (token != NULL) {
        if (token[0] >= '0' && token[0] <= '9') {
            // Push operand onto stack
            push(&stack[i], (operand_t){.op = ' ', .num = atof(token)});
            i++;
        } else {
            // Pop operands from stack and evaluate
            equation.op2 = pop(&stack[i]);
            equation.op1 = pop(&stack[i]);
            eval(&equation);
            push(&stack[i], equation.res);
            i++;
        }
        token = strtok(NULL, " ");
    }

    // Print result
    printf("Result: %.2lf\n", stack[i - 1].num);

    return 0;
}