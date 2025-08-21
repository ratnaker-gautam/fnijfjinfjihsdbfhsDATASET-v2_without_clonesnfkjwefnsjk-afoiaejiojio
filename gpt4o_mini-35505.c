//GPT-4o-mini DATASET v1.0 Category: Syntax parsing ; Style: synchronous
#include <stdio.h>
#include <stdlib.h>
#include <ctype.h>
#include <string.h>

#define MAX_EXPR_LEN 100

typedef enum { NUMBER, OPERATOR, END } TokenType;

typedef struct {
    TokenType type;
    union {
        double value;     // For numbers
        char operator;    // For operators
    };
} Token;

char* input;
int current_position;

Token get_next_token() {
    Token token;
    
    while (isspace(input[current_position])) {
        current_position++;
    }

    if (isdigit(input[current_position])) {
        char* end_ptr;
        token.type = NUMBER;
        token.value = strtod(&input[current_position], &end_ptr);
        current_position = end_ptr - input;
        return token;
    }

    if (input[current_position] == '\0') {
        token.type = END;
        return token;
    }

    token.type = OPERATOR;
    token.operator = input[current_position++];
    return token;
}

double parse_expression();

double parse_primary() {
    Token token = get_next_token();
    if (token.type == NUMBER) {
        return token.value;
    }
    fprintf(stderr, "Error: Expected a number.\n");
    exit(EXIT_FAILURE);
}

double parse_term() {
    double result = parse_primary();
    Token token = get_next_token();

    while (token.type == OPERATOR && (token.operator == '*' || token.operator == '/')) {
        if (token.operator == '*') {
            result *= parse_primary();
        } else if (token.operator == '/') {
            double divisor = parse_primary();
            if (divisor == 0) {
                fprintf(stderr, "Error: Division by zero.\n");
                exit(EXIT_FAILURE);
            }
            result /= divisor;
        }
        token = get_next_token();
    }

    current_position -= (token.type == OPERATOR) ? 1 : 0; // Push back the operator
    return result;
}

double parse_expression() {
    double result = parse_term();
    Token token = get_next_token();

    while (token.type == OPERATOR && (token.operator == '+' || token.operator == '-')) {
        if (token.operator == '+') {
            result += parse_term();
        } else if (token.operator == '-') {
            result -= parse_term();
        }
        token = get_next_token();
    }

    current_position -= (token.type == OPERATOR) ? 1 : 0; // Push back the operator
    return result;
}

int main() {
    char expression[MAX_EXPR_LEN];

    printf("Enter an arithmetic expression (e.g., 2 + 3 * 4 - 5 / 1): ");
    fgets(expression, sizeof(expression), stdin);
    
    // Remove trailing newline character
    expression[strcspn(expression, "\n")] = 0;
    
    input = expression;
    current_position = 0;

    double result = parse_expression();
    Token end_token = get_next_token();
    
    if (end_token.type != END) {
        fprintf(stderr, "Error: Unexpected token after expression.\n");
        return EXIT_FAILURE;
    }

    printf("Result: %f\n", result);
    return EXIT_SUCCESS;
}