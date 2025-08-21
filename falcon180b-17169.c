//Falcon-180B DATASET v1.0 Category: Scientific Calculator Implementation ; Style: intelligent
#include <stdio.h>
#include <stdlib.h>
#include <ctype.h>
#include <math.h>

int is_operator(char c) {
    switch (c) {
        case '+':
        case '-':
        case '*':
        case '/':
        case '^':
        case '(':
        case ')':
            return 1;
        default:
            return 0;
    }
}

int is_digit(char c) {
    return isdigit(c);
}

int is_whitespace(char c) {
    return isspace(c);
}

int is_equal(char c) {
    return c == '=';
}

int is_invalid(char c) {
    return!is_operator(c) &&!is_digit(c) &&!is_whitespace(c) &&!is_equal(c);
}

char* get_token(char* expression, int start, int end) {
    char* token = malloc(end - start + 1);
    int i;
    for (i = start; i <= end; i++) {
        token[i - start] = expression[i];
    }
    token[end - start] = '\0';
    return token;
}

int evaluate_expression(char* expression) {
    int i;
    for (i = 0; expression[i]!= '\0'; i++) {
        if (is_whitespace(expression[i])) {
            continue;
        }
        if (is_operator(expression[i])) {
            if (is_equal(expression[i])) {
                return 0;
            }
        } else if (is_digit(expression[i])) {
            int num = 0;
            while (isdigit(expression[i])) {
                num *= 10;
                num += expression[i] - '0';
                i++;
            }
            return num;
        } else {
            return -1;
        }
    }
    return -1;
}

int main() {
    char input[1000];
    while (1) {
        printf("Enter a mathematical expression: ");
        fgets(input, 1000, stdin);
        int result = evaluate_expression(input);
        if (result == -1) {
            printf("Invalid input\n");
        } else {
            printf("Result: %d\n", result);
        }
    }
    return 0;
}