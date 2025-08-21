//GPT-4o-mini DATASET v1.0 Category: Syntax parsing ; Style: immersive
#include <stdio.h>
#include <stdlib.h>
#include <ctype.h>
#include <string.h>

#define MAX_TOKEN_LENGTH 100
#define MAX_EXPRESSION_LENGTH 256

typedef enum {
    TOKEN_NUMBER,
    TOKEN_OPERATOR,
    TOKEN_EOF,
    TOKEN_INVALID
} TokenType;

typedef struct {
    TokenType type;
    char value[MAX_TOKEN_LENGTH];
} Token;

char *expr;
int pos = 0;

Token get_next_token() {
    Token token;
    while (isspace(expr[pos])) {
        pos++;
    }

    if (pos >= strlen(expr)) {
        token.type = TOKEN_EOF;
        return token;
    }

    if (isdigit(expr[pos])) {
        int len = 0;
        while (isdigit(expr[pos]) && len < MAX_TOKEN_LENGTH - 1) {
            token.value[len++] = expr[pos++];
        }
        token.value[len] = '\0';
        token.type = TOKEN_NUMBER;
        return token;
    }

    if (strchr("+-*/", expr[pos])) {
        token.value[0] = expr[pos++];
        token.value[1] = '\0';
        token.type = TOKEN_OPERATOR;
        return token;
    }

    token.type = TOKEN_INVALID;
    token.value[0] = expr[pos++];
    token.value[1] = '\0';
    return token;
}

int evaluate(int left, char operator, int right) {
    switch (operator) {
        case '+': return left + right;
        case '-': return left - right;
        case '*': return left * right;
        case '/': return right != 0 ? left / right : 0; // Avoid division by zero
        default: return 0; // No valid operation
    }
}

void parse_expression() {
    Token current_token = get_next_token();
    if (current_token.type != TOKEN_NUMBER) {
        printf("Error: Expected a number\n");
        return;
    }

    int result = atoi(current_token.value);

    while (1) {
        current_token = get_next_token();
        if (current_token.type == TOKEN_EOF) {
            break;
        }

        if (current_token.type != TOKEN_OPERATOR) {
            printf("Error: Expected an operator\n");
            return;
        }

        char operator = current_token.value[0];
        current_token = get_next_token();

        if (current_token.type != TOKEN_NUMBER) {
            printf("Error: Expected a number\n");
            return;
        }
        
        int next_number = atoi(current_token.value);
        result = evaluate(result, operator, next_number);
    }

    printf("Result: %d\n", result);
}

int main() {
    expr = (char *)malloc(MAX_EXPRESSION_LENGTH);
    if (!expr) {
        fprintf(stderr, "Memory allocation failed\n");
        return 1;
    }

    printf("Enter a mathematical expression (e.g., 3 + 4 * 2 - 1): ");
    fgets(expr, MAX_EXPRESSION_LENGTH, stdin);
    expr[strcspn(expr, "\n")] = 0; // Remove newline from input

    parse_expression();

    free(expr);
    return 0;
}