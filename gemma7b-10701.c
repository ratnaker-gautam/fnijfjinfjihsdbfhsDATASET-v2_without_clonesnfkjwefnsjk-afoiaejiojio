//Gemma-7B DATASET v1.0 Category: Scientific Calculator Implementation ; Style: enthusiastic
#include <stdio.h>
#include <stdlib.h>

#define MAX_BUFFER_SIZE 1024

typedef struct Calculator {
    char buffer[MAX_BUFFER_SIZE];
    int position;
    int history[100];
    int historyPosition;
    char operator;
} Calculator;

Calculator calculator = {0};

void calculator_init() {
    calculator.position = 0;
    calculator.historyPosition = 0;
}

void calculator_add(char number) {
    calculator.buffer[calculator.position++] = number;
}

void calculator_operator(char operator) {
    calculator.operator = operator;
}

void calculator_clear() {
    calculator.position = 0;
    calculator.historyPosition = 0;
}

void calculator_history(char operator, int result) {
    calculator.history[calculator.historyPosition++] = operator;
    calculator.history[calculator.historyPosition++] = result;
}

int main() {
    calculator_init();

    char input;
    printf("Enter an expression: ");

    // Loop until the user enters an operator or a newline character
    while ((input = getchar()) != '+' && input != '-' && input != '*' && input != '/' && input != '\n') {
        calculator_add(input);
    }

    // Calculate the result of the expression
    int result = calculator_calculate();

    // Print the result of the expression
    printf("The result of the expression is: %d\n", result);

    // Store the operator and result in the history
    calculator_history(calculator.operator, result);

    // Display the history of operations
    printf("History of operations:\n");
    for (int i = 0; i < calculator.historyPosition; i++) {
        printf("%c %d\n", calculator.history[i], calculator.history[i+1]);
    }

    return 0;
}

int calculator_calculate() {
    int number1 = atoi(calculator.buffer);
    int number2 = atoi(calculator.buffer + calculator.position);

    switch (calculator.operator) {
        case '+':
            return number1 + number2;
        case '-':
            return number1 - number2;
        case '*':
            return number1 * number2;
        case '/':
            return number1 / number2;
        default:
            return 0;
    }
}