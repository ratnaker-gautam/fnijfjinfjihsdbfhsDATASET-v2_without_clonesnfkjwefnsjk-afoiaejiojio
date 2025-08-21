//Gemma-7B DATASET v1.0 Category: Scientific Calculator Implementation ; Style: surprised
#include <stdio.h>
#include <stdlib.h>
#include <math.h>

#define MAX_BUFFER_SIZE 256

typedef struct Calculator {
    char buffer[MAX_BUFFER_SIZE];
    int cursor;
    double result;
    double operand;
    char operator;
} Calculator;

Calculator* calculator_init() {
    Calculator* calc = (Calculator*)malloc(sizeof(Calculator));
    calc->cursor = 0;
    calc->result = 0.0;
    calc->operand = 0.0;
    calc->operator = '\0';
    return calc;
}

void calculator_add(Calculator* calc) {
    calc->buffer[calc->cursor++] = '+';
    calc->operand = calc->result + calc->operand;
    calc->result = calc->operand;
}

void calculator_subtract(Calculator* calc) {
    calc->buffer[calc->cursor++] = '-';
    calc->operand = calc->result - calc->operand;
    calc->result = calc->operand;
}

void calculator_multiply(Calculator* calc) {
    calc->buffer[calc->cursor++] = '*';
    calc->operand = calc->result * calc->operand;
    calc->result = calc->operand;
}

void calculator_divide(Calculator* calc) {
    calc->buffer[calc->cursor++] = '/';
    calc->operand = calc->result / calc->operand;
    calc->result = calc->operand;
}

void calculator_square(Calculator* calc) {
    calc->buffer[calc->cursor++] = '^';
    calc->operand = calc->result * calc->result;
    calc->result = calc->operand;
}

void calculator_sqrt(Calculator* calc) {
    calc->buffer[calc->cursor++] = '√';
    calc->operand = sqrt(calc->result);
    calc->result = calc->operand;
}

void calculator_clear(Calculator* calc) {
    calc->cursor = 0;
    calc->result = 0.0;
    calc->operand = 0.0;
    calc->operator = '\0';
}

int main() {
    Calculator* calc = calculator_init();

    char input;
    double num;

    printf("Enter an operation (+, -, *, /, ^, √, C): ");
    scanf("%c", &input);

    switch (input) {
        case '+':
            calculator_add(calc);
            break;
        case '-':
            calculator_subtract(calc);
            break;
        case '*':
            calculator_multiply(calc);
            break;
        case '/':
            calculator_divide(calc);
            break;
        case '^':
            calculator_square(calc);
            break;
        case '√':
            calculator_sqrt(calc);
            break;
        case 'C':
            calculator_clear(calc);
            break;
        default:
            printf("Invalid input.\n");
    }

    printf("The result is: %.2lf\n", calc->result);

    free(calc);

    return 0;
}