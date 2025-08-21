//Gemma-7B DATASET v1.0 Category: Scientific Calculator Implementation ; Style: lively
#include <stdio.h>
#include <stdlib.h>

#define MAX_BUFFER_SIZE 256

typedef struct Calculator {
    char buffer[MAX_BUFFER_SIZE];
    int top;
    int state;
} Calculator;

void initializeCalculator(Calculator *calc) {
    calc->top = -1;
    calc->state = 0;
    calc->buffer[0] = '\0';
}

void addToBuffer(Calculator *calc, char number) {
    if (calc->top >= MAX_BUFFER_SIZE - 1) {
        return;
    }

    calc->buffer[++calc->top] = number;
    calc->buffer[calc->top + 1] = '\0';
}

void clearBuffer(Calculator *calc) {
    calc->top = -1;
    calc->buffer[0] = '\0';
}

int evaluateExpression(Calculator *calc) {
    int result = 0;
    char operator = '\0';

    for (int i = 0; calc->buffer[i] != '\0'; i++) {
        if (calc->buffer[i] >= 'a' && calc->buffer[i] <= 'z') {
            operator = calc->buffer[i];
        } else if (calc->buffer[i] >= '0' && calc->buffer[i] <= '9') {
            int number = calc->buffer[i] - '0';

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
                        return -1;
                    }
                    result /= number;
                    break;
            }
        }
    }

    return result;
}

int main() {
    Calculator calc;
    initializeCalculator(&calc);

    addToBuffer(&calc, '5');
    addToBuffer(&calc, '2');
    addToBuffer(&calc, '+');
    addToBuffer(&calc, '3');
    addToBuffer(&calc, '=');

    int result = evaluateExpression(&calc);

    if (result == -1) {
        printf("Error: division by zero\n");
    } else {
        printf("Result: %d\n", result);
    }

    clearBuffer(&calc);

    return 0;
}