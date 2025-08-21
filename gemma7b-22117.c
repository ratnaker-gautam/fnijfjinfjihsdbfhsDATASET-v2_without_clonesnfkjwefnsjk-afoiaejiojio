//Gemma-7B DATASET v1.0 Category: Scientific Calculator Implementation ; Style: Ken Thompson
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_BUFFER_SIZE 1024

char buffer[MAX_BUFFER_SIZE];

void clear_buffer() {
    memset(buffer, 0, MAX_BUFFER_SIZE);
}

void append_to_buffer(char c) {
    int i = 0;
    for (; buffer[i] && i < MAX_BUFFER_SIZE; i++) {
        if (buffer[i] == c) {
            return;
        }
    }
    buffer[i] = c;
}

int evaluate_expression() {
    char operator = buffer[0];
    int operand1 = atoi(&buffer[1]);
    int operand2 = atoi(&buffer[2]);

    switch (operator) {
        case '+':
            return operand1 + operand2;
        case '-':
            return operand1 - operand2;
        case '*':
            return operand1 * operand2;
        case '/':
            return operand1 / operand2;
        default:
            return -1;
    }
}

int main() {
    clear_buffer();
    append_to_buffer('5');
    append_to_buffer('+');
    append_to_buffer('3');
    append_to_buffer('=');

    int result = evaluate_expression();

    if (result != -1) {
        printf("The result is: %d\n", result);
    } else {
        printf("Error evaluating expression.\n");
    }

    return 0;
}