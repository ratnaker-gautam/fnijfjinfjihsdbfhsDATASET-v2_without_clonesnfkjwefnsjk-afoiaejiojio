//Gemma-7B DATASET v1.0 Category: Scientific Calculator Implementation ; Style: visionary
#include <stdio.h>
#include <stdlib.h>

#define MAX_BUFFER_SIZE 1024

typedef struct Calculator {
    char buffer[MAX_BUFFER_SIZE];
    int pos;
    int history[100];
    int historyPos;
} Calculator;

void initializeCalculator(Calculator *calc) {
    calc->pos = 0;
    calc->historyPos = 0;
}

void addToCalculator(Calculator *calc, char number) {
    if (calc->pos >= MAX_BUFFER_SIZE - 1) {
        return;
    }
    calc->buffer[calc->pos++] = number;
}

void calculate(Calculator *calc) {
    char operator = calc->buffer[calc->pos - 1];
    int num1 = atoi(calc->buffer);
    int num2 = atoi(calc->buffer + calc->pos);
    int result = 0;

    switch (operator) {
        case '+':
            result = num1 + num2;
            break;
        case '-':
            result = num1 - num2;
            break;
        case '*':
            result = num1 * num2;
            break;
        case '/':
            if (num2 == 0) {
                return;
            }
            result = num1 / num2;
            break;
    }

    addToHistory(calc, result);
    calc->pos = 0;
    printf("%d\n", result);
}

void addToHistory(Calculator *calc, int result) {
    if (calc->historyPos >= 100) {
        return;
    }
    calc->history[calc->historyPos++] = result;
}

int main() {
    Calculator calc;
    initializeCalculator(&calc);

    char input;
    printf("Enter an expression: ");
    scanf("%c", &input);

    while (input != '\n') {
        addToCalculator(&calc, input);
        scanf("%c", &input);
    }

    calculate(&calc);

    return 0;
}