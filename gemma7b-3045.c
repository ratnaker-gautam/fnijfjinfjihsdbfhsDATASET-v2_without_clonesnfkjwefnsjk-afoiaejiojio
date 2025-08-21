//Gemma-7B DATASET v1.0 Category: Scientific Calculator Implementation ; Style: brave
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_BUFFER_SIZE 1024

typedef struct Calculator {
    char buffer[MAX_BUFFER_SIZE];
    int position;
    int history[10];
    int historyIndex;
} Calculator;

Calculator calc;

void initializeCalculator() {
    calc.position = 0;
    calc.historyIndex = 0;
    memset(calc.buffer, 0, MAX_BUFFER_SIZE);
}

void addToBuffer(char character) {
    if (calc.position >= MAX_BUFFER_SIZE - 1) {
        return;
    }

    calc.buffer[calc.position++] = character;
}

void clearBuffer() {
    calc.position = 0;
    memset(calc.buffer, 0, MAX_BUFFER_SIZE);
}

void addToHistory(char operation, int result) {
    calc.history[calc.historyIndex++] = operation;
    calc.history[calc.historyIndex++] = result;
}

int calculate(char operation, int operand) {
    switch (operation) {
        case '+':
            return calc.buffer[0] + operand;
        case '-':
            return calc.buffer[0] - operand;
        case '*':
            return calc.buffer[0] * operand;
        case '/':
            return calc.buffer[0] / operand;
        default:
            return -1;
    }
}

int main() {
    initializeCalculator();

    char input[MAX_BUFFER_SIZE];
    printf("Enter an expression: ");
    fgets(input, MAX_BUFFER_SIZE, stdin);

    char* token = strtok(input, " ");

    while (token) {
        char operation = token[0];
        int operand = atoi(token + 1);

        switch (operation) {
            case 'c':
                clearBuffer();
                break;
            case '=':
                addToHistory(operation, calculate(operation, operand));
                printf("Result: %d\n", calc.history[calc.historyIndex - 2]);
                break;
            default:
                addToBuffer(operation);
                addToBuffer(operand);
                break;
        }

        token = strtok(NULL, " ");
    }

    return 0;
}