//GPT-4o-mini DATASET v1.0 Category: Syntax parsing ; Style: surprised
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>

#define MAX_INPUT 100

// Enum to define token types
typedef enum {
    TOKEN_NUMBER,
    TOKEN_OPERATOR,
    TOKEN_UNKNOWN,
    TOKEN_END
} TokenType;

// Structure to define a token
typedef struct {
    TokenType type;
    union {
        double number;
        char operator;
    } value;
} Token;

// Function prototypes
Token getNextToken(const char **expression);
void parseExpression(const char *expression);
void displayToken(Token token);

int main() {
    char input[MAX_INPUT];

    printf("Surprise! Let's parse some mathematical expressions!\n");
    printf("Enter an expression (e.g., 3 + 5 * (2 - 8)): ");
    fgets(input, MAX_INPUT, stdin);

    // Replace newline character with null terminator
    input[strcspn(input, "\n")] = '\0';

    printf("You entered: %s\n", input);
    parseExpression(input);

    return 0;
}

// Function to get the next token from the expression
Token getNextToken(const char **expression) {
    Token token;

    // Skip whitespace
    while (isspace(**expression)) {
        (*expression)++;
    }

    // Check for end of expression
    if (**expression == '\0') {
        token.type = TOKEN_END;
        return token;
    }

    // Check for number
    if (isdigit(**expression) || (**expression == '-' && isdigit(*(*expression + 1)))) {
        token.type = TOKEN_NUMBER;
        token.value.number = strtod(*expression, (char **)expression);
        return token;
    }

    // Check for operators
    if (strchr("+-*/()", **expression)) {
        token.type = TOKEN_OPERATOR;
        token.value.operator = **expression;
        (*expression)++;
        return token;
    }

    // If none of the above, it's an unknown token
    token.type = TOKEN_UNKNOWN;
    (*expression)++;
    return token;
}

// Function to parse the expression and display tokens
void parseExpression(const char *expression) {
    Token token;
    printf("Parsing the expression...\n");

    while (1) {
        token = getNextToken(&expression);
        if (token.type == TOKEN_END) {
            printf("End of expression reached!\n");
            break;
        }
        displayToken(token);
    }
}

// Function to display the token based on its type
void displayToken(Token token) {
    switch (token.type) {
        case TOKEN_NUMBER:
            printf("Found number: %.2f\n", token.value.number);
            break;
        case TOKEN_OPERATOR:
            printf("Found operator: %c\n", token.value.operator);
            break;
        case TOKEN_UNKNOWN:
            printf("Found unknown token!\n");
            break;
        default:
            break;
    }
}