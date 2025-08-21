//MISTRAL-7B DATASET v1.0 Category: Cat Language Translator ; Style: active
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

typedef struct {
    char symbol;
    int priority;
} Token;

char precedence(char op) {
    switch (op) {
        case '+':
        case '-':
            return 1;
        case '*':
        case '/':
            return 2;
        case '^':
            return 3;
        default:
            return -1;
    }
}

int apply_operator(int left, int right, char op) {
    switch (op) {
        case '+':
            return left + right;
        case '-':
            return left - right;
        case '*':
            return left * right;
        case '/':
            return left / right;
        case '^':
            return pow(left, right);
        default:
            fprintf(stderr, "Invalid operator: %c\n", op);
            exit(1);
    }
}

void match(char expected, char actual) {
    if (expected != actual) {
        fprintf(stderr, "Expected %c, got %c\n", expected, actual);
        exit(1);
    }
}

void consume(char **input) {
    (*input)++;
}

int factor(char **input) {
    char c = **input;

    if (c == '(') {
        consume(input);
        int result = expression(*input);
        match(')', *input);
        return result;
    }

    if (isdigit(c)) {
        int number = 0;
        while (isdigit(**input)) {
            number = number * 10 + (**input - '0');
            consume(input);
        }
        return number;
    }

    match('(', *input);
    int result = term(*input);
    match(')', *input);
    return result;
}

int term(char **input) {
    int factor_value = factor(input);

    while (precedence(**input) >= precedence('*') || precedence(**input) >= precedence('+')) {
        char operator = **input;
        consume(input);

        int right = factor(input);
        int left = factor_value;
        factor_value = apply_operator(left, right, operator);
    }

    return factor_value;
}

int expression(char **input) {
    int term_value = term(input);

    while (precedence(**input) >= precedence('^')) {
        char operator = **input;
        consume(input);

        int right = term(input);
        int left = term_value;
        term_value = apply_operator(left, right, operator);
    }

    return term_value;
}

int main() {
    char input[100] = "2 + 3 * ( 4 + 5 ) ^ 2";
    char *input_ptr = input;

    int result = expression(&input_ptr);
    printf("Result: %d\n", result);

    return 0;
}