//GPT-4o-mini DATASET v1.0 Category: Syntax parsing ; Style: invasive
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>

#define MAX_LEN 100
#define MAX_TOKENS 50

typedef enum {
    TOKEN_NUMBER,
    TOKEN_OPERATOR,
    TOKEN_UNKNOWN
} TokenType;

typedef struct {
    TokenType type;
    char value[MAX_LEN];
} Token;

void parse_expression(const char *expression, Token tokens[], int *token_count) {
    const char *ptr = expression;
    int count = 0;

    while (*ptr != '\0' && count < MAX_TOKENS) {
        if (isspace(*ptr)) {
            ptr++;
            continue;
        }

        if (isdigit(*ptr)) {
            tokens[count].type = TOKEN_NUMBER;
            char *end;
            long num = strtol(ptr, &end, 10);
            snprintf(tokens[count].value, MAX_LEN, "%ld", num);
            ptr = end;
            count++;
        } else if (strchr("+-*/()", *ptr)) {
            tokens[count].type = TOKEN_OPERATOR;
            tokens[count].value[0] = *ptr;
            tokens[count].value[1] = '\0';
            ptr++;
            count++;
        } else {
            tokens[count].type = TOKEN_UNKNOWN;
            tokens[count].value[0] = *ptr;
            tokens[count].value[1] = '\0';
            ptr++;
            count++;
        }
    }
    *token_count = count;
}

void print_tokens(const Token tokens[], int token_count) {
    for (int i = 0; i < token_count; i++) {
        const char *type_str = (tokens[i].type == TOKEN_NUMBER) ? "Number" : 
                               (tokens[i].type == TOKEN_OPERATOR) ? "Operator" : 
                               "Unknown";
        printf("Token: %s, Type: %s\n", tokens[i].value, type_str);
    }
}

int evaluate_expression(const Token tokens[], int token_count) {
    // A simple evaluation just for illustration
    int result = 0;
    int current_number = 0;
    char current_operator = '+';

    for (int i = 0; i < token_count; i++) {
        if (tokens[i].type == TOKEN_NUMBER) {
            current_number = atoi(tokens[i].value);
            if (current_operator == '+') {
                result += current_number;
            } else if (current_operator == '-') {
                result -= current_number;
            } else if (current_operator == '*') {
                result *= current_number;
            } else if (current_operator == '/') {
                if (current_number != 0) {
                    result /= current_number;
                } else {
                    fprintf(stderr, "Error: Division by zero.\n");
                }
            }
        } else if (tokens[i].type == TOKEN_OPERATOR) {
            current_operator = tokens[i].value[0];
        }
    }

    return result;
}

int main() {
    char expression[MAX_LEN];
    Token tokens[MAX_TOKENS];
    int token_count = 0;

    printf("Enter a mathematical expression (e.g. 3 + 5 * (2 - 8)):\n");
    fgets(expression, MAX_LEN, stdin);

    // Remove newline from string if present
    expression[strcspn(expression, "\n")] = '\0';

    parse_expression(expression, tokens, &token_count);
    
    printf("\nParsed Tokens:\n");
    print_tokens(tokens, token_count);
    
    // Simple evaluation
    int result = evaluate_expression(tokens, token_count);
    printf("\nResult of the expression: %d\n", result);

    return 0;
}