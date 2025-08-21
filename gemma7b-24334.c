//Gemma-7B DATASET v1.0 Category: Scientific Calculator Implementation ; Style: brave
#include <stdio.h>
#include <stdlib.h>

#define MAX_BUFFER_SIZE 1024

typedef struct Calculator {
    char buffer[MAX_BUFFER_SIZE];
    int top;
    double result;
} Calculator;

void calculator_init(Calculator *calc) {
    calc->top = -1;
    calc->result = 0.0;
}

void calculator_push(Calculator *calc, char number) {
    calc->buffer[++calc->top] = number;
}

double calculator_pop(Calculator *calc) {
    if (calc->top == -1) {
        return -1.0;
    }
    return (double)calc->buffer[calc->top--];
}

void calculator_operator(Calculator *calc, char operator) {
    double operand1 = calculator_pop(calc);
    double operand2 = calculator_pop(calc);

    switch (operator) {
        case '+':
            calc->result = operand1 + operand2;
            break;
        case '-':
            calc->result = operand1 - operand2;
            break;
        case '*':
            calc->result = operand1 * operand2;
            break;
        case '/':
            if (operand2 == 0) {
                printf("Error: Divide by zero is not allowed.\n");
                return;
            }
            calc->result = operand1 / operand2;
            break;
        default:
            printf("Error: Invalid operator.\n");
            return;
    }
}

int main() {
    Calculator calc;
    calculator_init(&calc);

    char input[MAX_BUFFER_SIZE];
    printf("Enter an expression: ");
    scanf("%s", input);

    for (int i = 0; input[i] != '\0'; i++) {
        switch (input[i]) {
            case '0':
            case '1':
            case '2':
            case '3':
            case '4':
            case '5':
            case '6':
            case '7':
            case '8':
            case '9':
                calculator_push(&calc, input[i]);
                break;
            case '+':
            case '-':
            case '*':
            case '/':
                calculator_operator(&calc, input[i]);
                break;
            default:
                printf("Error: Invalid input.\n");
                return;
        }
    }

    printf("The result is: %.2lf\n", calc.result);

    return 0;
}