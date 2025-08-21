//GPT-4o-mini DATASET v1.0 Category: Syntax parsing ; Style: protected
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>

#define MAX_EXPR_LEN 256

typedef enum {
    TOKEN_NUMBER,
    TOKEN_PLUS,
    TOKEN_MINUS,
    TOKEN_MULTIPLY,
    TOKEN_DIVIDE,
    TOKEN_END,
    TOKEN_INVALID
} TokenType;

typedef struct {
    TokenType type;
    int value;
} Token;

char expression[MAX_EXPR_LEN];
int pos = 0;

Token next_token() {
    while (isspace(expression[pos])) {
        pos++;
    }

    if (isdigit(expression[pos])) {
        int num = 0;
        while (isdigit(expression[pos])) {
            num = num * 10 + (expression[pos] - '0');
            pos++;
        }
        return (Token){TOKEN_NUMBER, num};
    }

    if (expression[pos] == '+') {
        pos++;
        return (Token){TOKEN_PLUS, 0};
    }
    if (expression[pos] == '-') {
        pos++;
        return (Token){TOKEN_MINUS, 0};
    }
    if (expression[pos] == '*') {
        pos++;
        return (Token){TOKEN_MULTIPLY, 0};
    }
    if (expression[pos] == '/') {
        pos++;
        return (Token){TOKEN_DIVIDE, 0};
    }
    if (expression[pos] == '\0') {
        return (Token){TOKEN_END, 0};
    }

    return (Token){TOKEN_INVALID, 0};
}

int parse_expression();
int parse_term();
int parse_factor();

int parse_expression() {
    int result = parse_term();
    Token token = next_token();
    while (token.type == TOKEN_PLUS || token.type == TOKEN_MINUS) {
        if (token.type == TOKEN_PLUS) {
            result += parse_term();
        } else {
            result -= parse_term();
        }
        token = next_token();
    }

    pos--; // Unconsume the last token
    return result;
}

int parse_term() {
    int result = parse_factor();
    Token token = next_token();
    while (token.type == TOKEN_MULTIPLY || token.type == TOKEN_DIVIDE) {
        if (token.type == TOKEN_MULTIPLY) {
            result *= parse_factor();
        } else {
            int divisor = parse_factor();
            if (divisor == 0) {
                fprintf(stderr, "Error: Division by zero.\n");
                exit(EXIT_FAILURE);
            }
            result /= divisor;
        }
        token = next_token();
    }

    pos--; // Unconsume the last token
    return result;
}

int parse_factor() {
    Token token = next_token();
    if (token.type == TOKEN_NUMBER) {
        return token.value;
    } else {
        fprintf(stderr, "Error: Invalid factor.\n");
        exit(EXIT_FAILURE);
    }
}

int main() {
    printf("Enter an expression to evaluate (e.g., 3 + 5 * 2): ");
    fgets(expression, MAX_EXPR_LEN, stdin);
    expression[strcspn(expression, "\n")] = 0; // Remove newline character

    pos = 0; // Reset position for parsing
    int result = parse_expression();
    printf("Result: %d\n", result);

    return 0;
}