//GPT-4o-mini DATASET v1.0 Category: Syntax parsing ; Style: genius
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>

#define MAX_TOKENS 100
#define MAX_TOKEN_LENGTH 50

typedef enum {
    TOKEN_IDENTIFIER,
    TOKEN_NUMBER,
    TOKEN_OPERATOR,
    TOKEN_KEYWORD,
    TOKEN_PUNCTUATOR,
    TOKEN_UNKNOWN,
    TOKEN_END
} TokenType;

const char *keywords[] = {
    "int", "float", "double", "char", "return", "if", "else",
    "while", "for", "break", "continue", "void", "struct", NULL
};

typedef struct {
    char value[MAX_TOKEN_LENGTH];
    TokenType type;
} Token;

Token tokens[MAX_TOKENS];
int tokenCount = 0;

void addToken(const char *value, TokenType type) {
    if (tokenCount < MAX_TOKENS) {
        strncpy(tokens[tokenCount].value, value, MAX_TOKEN_LENGTH);
        tokens[tokenCount].value[MAX_TOKEN_LENGTH - 1] = '\0'; // Null-terminate
        tokens[tokenCount].type = type;
        tokenCount++;
    } else {
        fprintf(stderr, "Token limit exceeded.\n");
        exit(EXIT_FAILURE);
    }
}

int isKeyword(const char *word) {
    for (int i = 0; keywords[i]; i++) {
        if (strcmp(keywords[i], word) == 0) {
            return 1;
        }
    }
    return 0;
}

void tokenize(const char *source) {
    const char *ptr = source;
    while (*ptr) {
        while (isspace(*ptr)) ptr++; // Skip whitespace
        
        if (isalpha(*ptr)) {
            char buffer[MAX_TOKEN_LENGTH] = {0};
            int len = 0;
            while (isalnum(*ptr) || *ptr == '_') {
                if (len < MAX_TOKEN_LENGTH - 1) {
                    buffer[len++] = *ptr;
                }
                ptr++;
            }
            buffer[len] = '\0';
            addToken(buffer, isKeyword(buffer) ? TOKEN_KEYWORD : TOKEN_IDENTIFIER);
        } else if (isdigit(*ptr)) {
            char buffer[MAX_TOKEN_LENGTH] = {0};
            int len = 0;
            while (isdigit(*ptr)) {
                if (len < MAX_TOKEN_LENGTH - 1) {
                    buffer[len++] = *ptr;
                }
                ptr++;
            }
            buffer[len] = '\0';
            addToken(buffer, TOKEN_NUMBER);
        } else if (strchr("+-*/=><!%", *ptr)) {
            char buffer[2] = {0};
            buffer[0] = *ptr;
            addToken(buffer, TOKEN_OPERATOR);
            ptr++;
        } else if (strchr("(){}", *ptr)) {
            char buffer[2] = {0};
            buffer[0] = *ptr;
            addToken(buffer, TOKEN_PUNCTUATOR);
            ptr++;
        } else {
            char buffer[2] = {0};
            buffer[0] = *ptr;
            addToken(buffer, TOKEN_UNKNOWN);
            ptr++;
        }
    }
    
    // End token
    addToken("", TOKEN_END);
}

void printTokens() {
    for (int i = 0; i < tokenCount; i++) {
        switch (tokens[i].type) {
            case TOKEN_IDENTIFIER:
                printf("Identifier: %s\n", tokens[i].value);
                break;
            case TOKEN_NUMBER:
                printf("Number: %s\n", tokens[i].value);
                break;
            case TOKEN_OPERATOR:
                printf("Operator: %s\n", tokens[i].value);
                break;
            case TOKEN_KEYWORD:
                printf("Keyword: %s\n", tokens[i].value);
                break;
            case TOKEN_PUNCTUATOR:
                printf("Punctuator: %s\n", tokens[i].value);
                break;
            case TOKEN_UNKNOWN:
                printf("Unknown: %s\n", tokens[i].value);
                break;
            case TOKEN_END:
                printf("End of tokens\n");
                break;
        }
    }
}

int main() {
    const char *source = "int main() { return 42; }";
    
    printf("Tokenizing source code: \"%s\"\n", source);
    tokenize(source);
    printTokens();
    
    return 0;
}