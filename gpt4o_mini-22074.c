//GPT-4o-mini DATASET v1.0 Category: Syntax parsing ; Style: introspective
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>

#define MAX_EXPRESSION_LENGTH 100

typedef enum {
    TOKEN_NUMBER,
    TOKEN_OPERATOR,
    TOKEN_END
} TokenType;

typedef struct {
    TokenType type;
    union {
        double number;
        char operator;
    } value;
} Token;

char *expression;
size_t position = 0;

Token next_token() {
    Token token;
    while (isspace(expression[position])) position++;
    
    if (expression[position] == '\0') {
        token.type = TOKEN_END;
        return token;
    }
    
    if (isdigit(expression[position])) {
        token.type = TOKEN_NUMBER;
        char *end;
        token.value.number = strtod(&expression[position], &end);
        position = end - expression; // move the position to the end of the number
        return token;
    }
    
    if (strchr("+-*/()", expression[position])) {
        token.type = TOKEN_OPERATOR;
        token.value.operator = expression[position++];
        return token;
    }

    fprintf(stderr, "Invalid character: '%c'\n", expression[position]);
    exit(EXIT_FAILURE);
}

double evaluate_expression();
double evaluate_term();
double evaluate_factor();

double evaluate_expression() {
    double result = evaluate_term();
    
    Token token = next_token();
    while (token.type == TOKEN_OPERATOR && (token.value.operator == '+' || token.value.operator == '-')) {
        if (token.value.operator == '+') {
            result += evaluate_term();
        } else {
            result -= evaluate_term();
        }
        token = next_token();
    }
    
    position--; // unconsume the token
    return result;
}

double evaluate_term() {
    double result = evaluate_factor();
    
    Token token = next_token();
    while (token.type == TOKEN_OPERATOR && (token.value.operator == '*' || token.value.operator == '/')) {
        if (token.value.operator == '*') {
            result *= evaluate_factor();
        } else {
            result /= evaluate_factor();
        }
        token = next_token();
    }
    
    position--; // unconsume the token
    return result;
}

double evaluate_factor() {
    Token token = next_token();
    
    if (token.type == TOKEN_NUMBER) {
        return token.value.number;
    } else if (token.type == TOKEN_OPERATOR && token.value.operator == '(') {
        double result = evaluate_expression();
        token = next_token();
        if (token.type != TOKEN_OPERATOR || token.value.operator != ')') {
            fprintf(stderr, "Mismatched parentheses\n");
            exit(EXIT_FAILURE);
        }
        return result;
    }
    
    fprintf(stderr, "Unexpected token\n");
    exit(EXIT_FAILURE);
}

int main() {
    expression = malloc(MAX_EXPRESSION_LENGTH);
    if (expression == NULL) {
        fprintf(stderr, "Memory allocation failed\n");
        return EXIT_FAILURE;
    }

    printf("Enter an arithmetic expression: ");
    if (fgets(expression, MAX_EXPRESSION_LENGTH, stdin) == NULL) {
        fprintf(stderr, "Error reading input.\n");
        free(expression);
        return EXIT_FAILURE;
    }

    // Remove newline character if present
    size_t len = strlen(expression);
    if (expression[len - 1] == '\n') {
        expression[len - 1] = '\0';
    }

    double result = evaluate_expression();

    printf("Result: %lf\n", result);
    free(expression);
    
    return EXIT_SUCCESS;
}