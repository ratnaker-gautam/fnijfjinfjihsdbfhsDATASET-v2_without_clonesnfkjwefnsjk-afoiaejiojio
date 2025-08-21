//GPT-4o-mini DATASET v1.0 Category: Syntax parsing ; Style: portable
#include <stdio.h>
#include <stdlib.h>
#include <ctype.h>

enum TokenType {
    TOKEN_NUMBER,
    TOKEN_PLUS,
    TOKEN_MINUS,
    TOKEN_TIMES,
    TOKEN_DIVIDE,
    TOKEN_END,
    TOKEN_INVALID
};

typedef struct {
    enum TokenType type;
    double value;
} Token;

const char *input;
Token current_token;

void next_token() {
    while (isspace(*input)) {
        input++;
    }
    
    if (isdigit(*input)) {
        current_token.type = TOKEN_NUMBER;
        current_token.value = strtod(input, (char **)&input);
    } else {
        switch (*input) {
            case '+':
                current_token.type = TOKEN_PLUS;
                input++;
                break;
            case '-':
                current_token.type = TOKEN_MINUS;
                input++;
                break;
            case '*':
                current_token.type = TOKEN_TIMES;
                input++;
                break;
            case '/':
                current_token.type = TOKEN_DIVIDE;
                input++;
                break;
            case '\0':
                current_token.type = TOKEN_END;
                break;
            default:
                current_token.type = TOKEN_INVALID;
                break;
        }
    }
}

double parse_expression();

double parse_factor() {
    if (current_token.type == TOKEN_NUMBER) {
        double value = current_token.value;
        next_token();
        return value;
    }
    
    fprintf(stderr, "Error: Expected a number\n");
    exit(EXIT_FAILURE);
}

double parse_term() {
    double value = parse_factor();

    while (current_token.type == TOKEN_TIMES || current_token.type == TOKEN_DIVIDE) {
        if (current_token.type == TOKEN_TIMES) {
            next_token();
            value *= parse_factor();
        } else if (current_token.type == TOKEN_DIVIDE) {
            next_token();
            double divisor = parse_factor();
            if (divisor == 0) {
                fprintf(stderr, "Error: Division by zero\n");
                exit(EXIT_FAILURE);
            }
            value /= divisor;
        }
    }
    
    return value;
}

double parse_expression() {
    double value = parse_term();

    while (current_token.type == TOKEN_PLUS || current_token.type == TOKEN_MINUS) {
        if (current_token.type == TOKEN_PLUS) {
            next_token();
            value += parse_term();
        } else if (current_token.type == TOKEN_MINUS) {
            next_token();
            value -= parse_term();
        }
    }

    return value;
}

int main() {
    printf("Enter an arithmetic expression: ");
    char buffer[256];
    fgets(buffer, sizeof(buffer), stdin);
    input = buffer;

    next_token();
    double result = parse_expression();

    if (current_token.type == TOKEN_END) {
        printf("Result: %.2f\n", result);
    } else {
        fprintf(stderr, "Error: Unexpected token\n");
    }

    return 0;
}