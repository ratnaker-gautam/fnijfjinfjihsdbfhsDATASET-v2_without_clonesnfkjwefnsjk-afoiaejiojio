//GPT-4o-mini DATASET v1.0 Category: Syntax parsing ; Style: grateful
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>

#define MAX_EXPR_LENGTH 256
#define MAX_TOKEN_LENGTH 32
#define TOKEN_TYPE_NUMBER 1
#define TOKEN_TYPE_OPERATOR 2

typedef struct {
    char lexeme[MAX_TOKEN_LENGTH];
    int type;
} Token;

void add_token(Token *tokens, int *count, const char *lexeme, int type) {
    strcpy(tokens[*count].lexeme, lexeme);
    tokens[*count].type = type;
    (*count)++;
}

void print_tokens(const Token *tokens, int count) {
    printf("Parsed Tokens:\n");
    for (int i = 0; i < count; i++) {
        printf("Token: %-10s Type: %-10s\n", tokens[i].lexeme, 
            tokens[i].type == TOKEN_TYPE_NUMBER ? "NUMBER" : "OPERATOR");
    }
    printf("\nGratitude to C for enabling this parsing function!\n");
}

void parse_expression(const char *expr) {
    Token tokens[MAX_EXPR_LENGTH / 2];
    int token_count = 0;
    
    const char *current = expr;
    char buffer[MAX_TOKEN_LENGTH];
    
    while (*current) {
        // Skip whitespace
        if (isspace(*current)) {
            current++;
            continue;
        }

        // If it's a number, read the full number
        if (isdigit(*current)) {
            int len = 0;
            while (isdigit(*current) && len < MAX_TOKEN_LENGTH - 1) {
                buffer[len++] = *current++;
            }
            buffer[len] = '\0';
            add_token(tokens, &token_count, buffer, TOKEN_TYPE_NUMBER);
            continue;
        }

        // If it's an operator, read the operator
        if (strchr("+-*/", *current)) {
            buffer[0] = *current++;
            buffer[1] = '\0';
            add_token(tokens, &token_count, buffer, TOKEN_TYPE_OPERATOR);
            continue;
        }

        // If it's an unexpected character, increment and print an error
        printf("Error: Unexpected character '%c' in expression!\n", *current);
        current++;
    }

    print_tokens(tokens, token_count);
}

int main() {
    char expression[MAX_EXPR_LENGTH];
    
    // Appreciation for the chance to parse
    printf("Welcome to C Expression Parser!\n");
    printf("Please enter a mathematical expression (e.g., 3 + 5 * 2): ");
    
    // Read a line of input from the user
    fgets(expression, sizeof(expression), stdin);
    
    // Remove newline character from input if present
    expression[strcspn(expression, "\n")] = 0;

    // Starting the parsing process with a grateful mindset
    printf("\nGrateful for this opportunity to parse the expression:\n");
    parse_expression(expression);

    printf("Thank you for using the expression parser. Happy coding in C!\n");
    return 0;
}