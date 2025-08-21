//GPT-4o-mini DATASET v1.0 Category: Syntax parsing ; Style: peaceful
#include <stdio.h>
#include <stdlib.h>
#include <ctype.h>
#include <string.h>

#define MAX_LENGTH 100

int position = 0;
char expression[MAX_LENGTH];

int get_next_char() {
    return expression[position++];
}

void unread_char() {
    position--;
}

void clear_expression() {
    memset(expression, 0, sizeof(expression));
    position = 0;
}

int parse_expression();
int parse_term();
int parse_factor();

int evaluate(int left, char operator, int right) {
    switch (operator) {
        case '+': return left + right;
        case '-': return left - right;
        case '*': return left * right;
        case '/':
            if (right != 0) return left / right;
            else {
                printf("Error: Division by zero.\n");
                exit(EXIT_FAILURE);
            }
        default:
            printf("Error: Unknown operator %c\n", operator);
            exit(EXIT_FAILURE);
    }
}

int parse_factor() {
    int value = 0;
    char ch = get_next_char();

    if (isdigit(ch)) {
        unread_char();
        scanf("%d", &value);
        return value;
    } 
    else if (ch == '(') {
        int result = parse_expression();
        ch = get_next_char(); // Expecting ')'
        if (ch != ')') {
            printf("Error: Missing closing parenthesis.\n");
            exit(EXIT_FAILURE);
        }
        return result;
    } 
    else {
        printf("Error: Unexpected character %c\n", ch);
        exit(EXIT_FAILURE);
    }
}

int parse_term() {
    int left = parse_factor();
    char operator;

    while (1) {
        operator = get_next_char();
        if (operator == '*' || operator == '/') {
            int right = parse_factor();
            left = evaluate(left, operator, right);
        } 
        else {
            unread_char();
            break;
        }
    }
    return left;
}

int parse_expression() {
    int left = parse_term();
    char operator;

    while (1) {
        operator = get_next_char();
        if (operator == '+' || operator == '-') {
            int right = parse_term();
            left = evaluate(left, operator, right);
        } 
        else {
            unread_char();
            break;
        }
    }
    return left;
}

int main() {
    printf("Peaceful Arithmetic Expression Parser\n");
    printf("Type your expression and end with a new line:\n");
    
    clear_expression();
    fgets(expression, sizeof(expression), stdin);

    int result = parse_expression();
    printf("The result is: %d\n", result);
    
    return EXIT_SUCCESS;
}