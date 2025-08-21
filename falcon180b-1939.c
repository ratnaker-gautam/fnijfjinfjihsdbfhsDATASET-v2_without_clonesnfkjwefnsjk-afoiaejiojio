//Falcon-180B DATASET v1.0 Category: Scientific Calculator Implementation ; Style: peaceful
#include <stdio.h>
#include <stdlib.h>
#include <ctype.h>
#include <math.h>

#define MAX_SIZE 100

char input[MAX_SIZE];
int pos = 0;

void push(char c) {
    if (pos < MAX_SIZE - 1) {
        input[pos++] = c;
        input[pos] = '\0';
    }
}

char pop() {
    if (pos > 0) {
        return input[--pos];
    }
    return '\0';
}

int is_operator(char c) {
    switch (c) {
        case '+':
        case '-':
        case '*':
        case '/':
            return 1;
        default:
            return 0;
    }
}

int is_digit(char c) {
    if (c >= '0' && c <= '9') {
        return 1;
    }
    return 0;
}

int precedence(char op) {
    switch (op) {
        case '+':
        case '-':
            return 1;
        case '*':
        case '/':
            return 2;
        default:
            return -1;
    }
}

void evaluate() {
    char op;
    while ((op = pop())!= '\0') {
        if (is_operator(op)) {
            char right = pop();
            char left = pop();
            push(op);
            push(left);
            push(right);
        }
    }
}

double perform_operation(char op, double left, double right) {
    switch (op) {
        case '+':
            return left + right;
        case '-':
            return left - right;
        case '*':
            return left * right;
        case '/':
            return left / right;
        default:
            return 0;
    }
}

int main() {
    printf("Enter an expression: ");
    fgets(input, MAX_SIZE, stdin);

    evaluate();

    double result = perform_operation(pop(), atof(input), 0);

    printf("Result: %.2f\n", result);

    return 0;
}