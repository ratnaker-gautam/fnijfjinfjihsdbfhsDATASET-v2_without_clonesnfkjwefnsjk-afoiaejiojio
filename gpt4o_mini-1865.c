//GPT-4o-mini DATASET v1.0 Category: Syntax parsing ; Style: portable
#include <stdio.h>
#include <stdlib.h>
#include <ctype.h>
#include <string.h>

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
    int value;  // For storing numeric values
} Token;

const char* input;
Token current_token;

void error(const char* message) {
    fprintf(stderr, "Error: %s\n", message);
    exit(EXIT_FAILURE);
}

Token get_next_token() {
    while (*input != '\0') {
        if (isspace(*input)) {
            input++;
            continue;
        }

        if (isdigit(*input)) {
            int value = 0;
            while (isdigit(*input)) {
                value = value * 10 + (*input - '0');
                input++;
            }
            return (Token){TOKEN_NUMBER, value};
        }

        if (*input == '+') {
            input++;
            return (Token){TOKEN_PLUS, 0};
        }

        if (*input == '-') {
            input++;
            return (Token){TOKEN_MINUS, 0};
        }

        if (*input == '*') {
            input++;
            return (Token){TOKEN_MULTIPLY, 0};
        }

        if (*input == '/') {
            input++;
            return (Token){TOKEN_DIVIDE, 0};
        }

        error("Invalid token");
    }

    return (Token){TOKEN_END, 0};
}

void consume(TokenType type) {
    if (current_token.type == type) {
        current_token = get_next_token();
    } else {
        error("Unexpected token");
    }
}

int parse_factor() {
    if (current_token.type == TOKEN_NUMBER) {
        int value = current_token.value;
        consume(TOKEN_NUMBER);
        return value;
    }

    error("Expected a number");
    return 0;  // Unreachable, but prevents compiler warnings
}

int parse_term() {
    int result = parse_factor();

    while (current_token.type == TOKEN_MULTIPLY || current_token.type == TOKEN_DIVIDE) {
        TokenType op = current_token.type;
        consume(op);

        int next_factor = parse_factor();
        if (op == TOKEN_MULTIPLY) {
            result *= next_factor;
        } else {
            if (next_factor == 0) {
                error("Division by zero");
            }
            result /= next_factor;
        }
    }

    return result;
}

int parse_expression() {
    int result = parse_term();

    while (current_token.type == TOKEN_PLUS || current_token.type == TOKEN_MINUS) {
        TokenType op = current_token.type;
        consume(op);

        int next_term = parse_term();
        if (op == TOKEN_PLUS) {
            result += next_term;
        } else {
            result -= next_term;
        }
    }

    return result;
}

int main() {
    char expression[256];
    printf("Enter an arithmetic expression: ");
    fgets(expression, sizeof(expression), stdin);

    // Remove the newline character from input if present
    expression[strcspn(expression, "\n")] = 0;

    input = expression;
    current_token = get_next_token();

    int result = parse_expression();

    if (current_token.type != TOKEN_END) {
        error("Unexpected extra tokens after expression");
    }

    printf("Result: %d\n", result);
    return EXIT_SUCCESS;
}