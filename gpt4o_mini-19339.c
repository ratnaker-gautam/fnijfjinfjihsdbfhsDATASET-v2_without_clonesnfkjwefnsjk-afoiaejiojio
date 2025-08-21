//GPT-4o-mini DATASET v1.0 Category: Syntax parsing ; Style: puzzling
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>

#define MAX_TOKEN_LENGTH 100
#define MAX_LINE_LENGTH 256

typedef enum {
    TOKEN_ID,
    TOKEN_NUMBER,
    TOKEN_OPERATOR,
    TOKEN_UNKNOWN,
    TOKEN_END
} TokenType;

typedef struct {
    TokenType type;
    char value[MAX_TOKEN_LENGTH];
} Token;

void skipWhitespace(char **p) {
    while (isspace(**p)) (*p)++;
}

Token getNextToken(char **input) {
    Token token;
    char *start = *input;

    skipWhitespace(input);

    if (**input == '\0') {
        token.type = TOKEN_END;
        return token;
    }

    if (isalpha(**input)) {
        while (isalnum(**input) || **input == '_') (*input)++;
        strncpy(token.value, start, *input - start);
        token.value[*input - start] = '\0';
        token.type = TOKEN_ID;
    } else if (isdigit(**input)) {
        while (isdigit(**input)) (*input)++;
        strncpy(token.value, start, *input - start);
        token.value[*input - start] = '\0';
        token.type = TOKEN_NUMBER;
    } else if (strchr("+-*/=;", **input)) {
        token.value[0] = **input;
        token.value[1] = '\0';
        token.type = TOKEN_OPERATOR;
        (*input)++;
    } else {
        token.type = TOKEN_UNKNOWN;
        token.value[0] = **input;
        token.value[1] = '\0';
        (*input)++;
    }
    
    return token;
}

void parseLine(char *line) {
    Token token;
    char *input = line;

    while ((token = getNextToken(&input)).type != TOKEN_END) {
        switch (token.type) {
            case TOKEN_ID:
                printf("Identifier: %s\n", token.value);
                break;
            case TOKEN_NUMBER:
                printf("Number: %s\n", token.value);
                break;
            case TOKEN_OPERATOR:
                printf("Operator: %s\n", token.value);
                break;
            case TOKEN_UNKNOWN:
                printf("Unknown: %s\n", token.value);
                break;
        }
    }
}

int main() {
    char buffer[MAX_LINE_LENGTH];

    printf("Welcome to the C Syntax Parser!\n");
    printf("Type your C-like statements below (type 'exit' to quit):\n");

    while (1) {
        printf("> ");
        if (!fgets(buffer, sizeof(buffer), stdin)) break; // Handle EOF
        if (strcmp(buffer, "exit\n") == 0) break; // Exit condition

        parseLine(buffer);
        printf(" -- Parsed the line above with great care! -- \n");
    }

    printf("Thank you for using the C Syntax Parser. Goodbye!\n");
    return 0;
}