//Gemma-7B DATASET v1.0 Category: Scientific Calculator Implementation ; Style: modular
#include <stdio.h>
#include <stdlib.h>
#include <math.h>

#define MAX_BUFFER_SIZE 1024

typedef struct Calculator {
    char buffer[MAX_BUFFER_SIZE];
    int pos;
    int history[10];
    int historyPos;
    char operator;
} Calculator;

void initCalculator(Calculator *calc) {
    calc->pos = 0;
    calc->historyPos = 0;
    calc->operator = '\0';
}

void addNumber(Calculator *calc, int num) {
    char number[11];
    sprintf(number, "%d", num);
    addToBuffer(calc, number);
}

void addOperator(Calculator *calc, char op) {
    calc->operator = op;
}

void calculate(Calculator *calc) {
    switch (calc->operator) {
        case '+':
            addNumbers(calc);
            break;
        case '-':
            subtractNumbers(calc);
            break;
        case '*':
            multiplyNumbers(calc);
            break;
        case '/':
            divideNumbers(calc);
            break;
        default:
            break;
    }
}

void addToBuffer(Calculator *calc, char *number) {
    int i = 0;
    while (calc->buffer[calc->pos] != '\0' && calc->pos < MAX_BUFFER_SIZE) {
        calc->buffer[calc->pos++] = number[i++];
    }
    calc->buffer[calc->pos] = '\0';
}

void addNumbers(Calculator *calc) {
    int num1 = atoi(calc->buffer);
    int num2 = atoi(calc->buffer + calc->pos - 1);
    int result = num1 + num2;
    addNumber(calc, result);
}

void subtractNumbers(Calculator *calc) {
    int num1 = atoi(calc->buffer);
    int num2 = atoi(calc->buffer + calc->pos - 1);
    int result = num1 - num2;
    addNumber(calc, result);
}

void multiplyNumbers(Calculator *calc) {
    int num1 = atoi(calc->buffer);
    int num2 = atoi(calc->buffer + calc->pos - 1);
    int result = num1 * num2;
    addNumber(calc, result);
}

void divideNumbers(Calculator *calc) {
    int num1 = atoi(calc->buffer);
    int num2 = atoi(calc->buffer + calc->pos - 1);
    int result = num1 / num2;
    addNumber(calc, result);
}

int main() {
    Calculator calc;
    initCalculator(&calc);

    // Calculate 5 + 10 = 15
    addNumber(&calc, 5);
    addOperator(&calc, '+');
    addNumber(&calc, 10);
    calculate(&calc);

    // Calculate 15 - 3 = 12
    addNumber(&calc, 15);
    addOperator(&calc, '-');
    addNumber(&calc, 3);
    calculate(&calc);

    // Calculate 12 * 2 = 24
    addNumber(&calc, 12);
    addOperator(&calc, '*');
    addNumber(&calc, 2);
    calculate(&calc);

    // Calculate 24 / 4 = 6
    addNumber(&calc, 24);
    addOperator(&calc, '/');
    addNumber(&calc, 4);
    calculate(&calc);

    return 0;
}