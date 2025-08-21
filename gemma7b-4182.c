//Gemma-7B DATASET v1.0 Category: Scientific Calculator Implementation ; Style: complete
#include <stdio.h>
#include <stdlib.h>
#include <math.h>

#define MAX_BUFFER_SIZE 1024

char buffer[MAX_BUFFER_SIZE];
int buffer_position = 0;
double result = 0.0;
char operator = '\0';

void clear_buffer() {
    buffer_position = 0;
    result = 0.0;
    operator = '\0';
}

void add_number(double number) {
    if (buffer_position >= MAX_BUFFER_SIZE - 1) {
        return;
    }

    buffer[buffer_position++] = number;
    buffer[buffer_position] = '\0';
}

void set_operator(char op) {
    operator = op;
}

double calculate() {
    switch (operator) {
        case '+':
            result = buffer[0] + buffer[1];
            break;
        case '-':
            result = buffer[0] - buffer[1];
            break;
        case '*':
            result = buffer[0] * buffer[1];
            break;
        case '/':
            result = buffer[0] / buffer[1];
            break;
        case '^':
            result = pow(buffer[0], buffer[1]);
            break;
        default:
            return -1;
    }

    return result;
}

int main() {
    clear_buffer();
    add_number(5.0);
    add_number(10.0);
    set_operator('+');
    add_number(2.0);
    calculate();
    printf("The result is: %.2lf\n", result);

    clear_buffer();
    add_number(8.0);
    add_number(12.0);
    set_operator('-');
    add_number(4.0);
    calculate();
    printf("The result is: %.2lf\n", result);

    return 0;
}