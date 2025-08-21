//Gemma-7B DATASET v1.0 Category: Scientific Calculator Implementation ; Style: post-apocalyptic
#include <stdio.h>
#include <stdlib.h>

#define MAX_BUFFER_SIZE 1024

typedef struct Calculator {
    char buffer[MAX_BUFFER_SIZE];
    int pos;
    int state;
} Calculator;

void initializeCalculator(Calculator *calc) {
    calc->pos = 0;
    calc->state = 0;
    calc->buffer[0] = '\0';
}

void addToBuffer(Calculator *calc, char ch) {
    if (calc->pos >= MAX_BUFFER_SIZE - 1) {
        return;
    }
    calc->buffer[calc->pos++] = ch;
    calc->buffer[calc->pos] = '\0';
}

void clearBuffer(Calculator *calc) {
    calc->pos = 0;
    calc->buffer[0] = '\0';
}

void calculate(Calculator *calc) {
    int i = 0;
    double result = 0;
    double number = 0;
    char operator = '\0';

    for (i = 0; calc->buffer[i] != '\0'; i++) {
        switch (calc->buffer[i]) {
            case '+':
                operator = '+';
                break;
            case '-':
                operator = '-';
                break;
            case '*':
                operator = '*';
                break;
            case '/':
                operator = '/';
                break;
            default:
                number = number * 10 + calc->buffer[i] - '0';
                break;
        }

        switch (operator) {
            case '+':
                result += number;
                break;
            case '-':
                result -= number;
                break;
            case '*':
                result *= number;
                break;
            case '/':
                if (number == 0) {
                    return;
                }
                result /= number;
                break;
            default:
                return;
        }

        clearBuffer(calc);
        addToBuffer(calc, (int)result);
    }

    printf("%s = %lf\n", calc->buffer, result);
}

int main() {
    Calculator calc;
    initializeCalculator(&calc);

    addToBuffer(&calc, '5');
    addToBuffer(&calc, '+');
    addToBuffer(&calc, '3');
    addToBuffer(&calc, '=');

    calculate(&calc);

    return 0;
}