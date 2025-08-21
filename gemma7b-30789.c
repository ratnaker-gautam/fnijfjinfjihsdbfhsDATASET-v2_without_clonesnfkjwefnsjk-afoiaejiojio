//Gemma-7B DATASET v1.0 Category: Scientific Calculator Implementation ; Style: real-life
#include <stdio.h>
#include <stdlib.h>

#define MAX_BUFFER_SIZE 256

typedef struct Calculator {
    char buffer[MAX_BUFFER_SIZE];
    int position;
    int history[10];
    int historyIndex;
} Calculator;

void calculate(Calculator *calc) {
    char operator = calc->buffer[calc->position - 1];
    int operand1 = atoi(calc->buffer);
    int operand2 = atoi(calc->buffer + calc->position);

    switch (operator) {
        case '+':
            calc->history[calc->historyIndex++] = operand1 + operand2;
            sprintf(calc->buffer, "%d", operand1 + operand2);
            break;
        case '-':
            calc->history[calc->historyIndex++] = operand1 - operand2;
            sprintf(calc->buffer, "%d", operand1 - operand2);
            break;
        case '*':
            calc->history[calc->historyIndex++] = operand1 * operand2;
            sprintf(calc->buffer, "%d", operand1 * operand2);
            break;
        case '/':
            if (operand2 == 0) {
                printf("Error: division by zero\n");
                return;
            }
            calc->history[calc->historyIndex++] = operand1 / operand2;
            sprintf(calc->buffer, "%d", operand1 / operand2);
            break;
        default:
            printf("Error: invalid operator\n");
            return;
    }

    calc->position++;
}

int main() {
    Calculator calc;
    calc.position = 0;
    calc.historyIndex = 0;

    char input[MAX_BUFFER_SIZE];

    printf("Enter an expression: ");
    fgets(input, MAX_BUFFER_SIZE, stdin);

    // Parse the input expression and calculate the result
    for (int i = 0; input[i] != '\0'; i++) {
        if (input[i] >= '0' && input[i] <= '9') {
            calc.buffer[calc.position++] = input[i];
        } else if (input[i] == '+' || input[i] == '-' || input[i] == '*' || input[i] == '/') {
            calculate(&calc);
        }
    }

    // Print the result
    printf("Result: %s\n", calc.buffer);

    // Print the history
    printf("History: ");
    for (int i = 0; i < calc.historyIndex; i++) {
        printf("%d ", calc.history[i]);
    }
    printf("\n");

    return 0;
}