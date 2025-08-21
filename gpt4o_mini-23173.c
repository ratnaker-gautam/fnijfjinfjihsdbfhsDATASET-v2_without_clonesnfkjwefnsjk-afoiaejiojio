//GPT-4o-mini DATASET v1.0 Category: Syntax parsing ; Style: innovative
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>

#define MAX_LENGTH 1024
#define KEYWORD_COUNT 6

typedef enum {
    KEYWORD,
    IDENTIFIER,
    NUMBER,
    SYMBOL,
    UNKNOWN
} TokenType;

const char *keywords[KEYWORD_COUNT] = {
    "int", "float", "return", "if", "else", "for"
};

typedef struct {
    TokenType type;
    char lexeme[MAX_LENGTH];
} Token;

void print_token(Token token) {
    const char *type_names[] = {"KEYWORD", "IDENTIFIER", "NUMBER", "SYMBOL", "UNKNOWN"};
    printf("Token: %-15s Type: %-10s\n", token.lexeme, type_names[token.type]);
}

int is_keyword(const char *word) {
    for (int i = 0; i < KEYWORD_COUNT; i++) {
        if (strcmp(word, keywords[i]) == 0) {
            return 1;
        }
    }
    return 0;
}

Token next_token(const char **input) {
    Token token;
    token.type = UNKNOWN;
    int len = strlen(*input);
    
    while (isspace(**input)) (*input)++;  // Skip whitespace

    if (isalpha(**input)) {  // Identifiers or keywords
        const char *start = *input;
        while (isalnum(**input) || **input == '_') (*input)++;
        int length = *input - start;
        strncpy(token.lexeme, start, length);
        token.lexeme[length] = '\0';

        if (is_keyword(token.lexeme)) {
            token.type = KEYWORD;
        } else {
            token.type = IDENTIFIER;
        }
    } else if (isdigit(**input)) {  // Numbers
        const char *start = *input;
        while (isdigit(**input)) (*input)++;
        int length = *input - start;
        strncpy(token.lexeme, start, length);
        token.lexeme[length] = '\0';
        token.type = NUMBER;
    } else if (strchr("(){};,+-*/", **input)) {  // Symbols
        token.lexeme[0] = **input;
        token.lexeme[1] = '\0';
        token.type = SYMBOL;
        (*input)++;
    } else if (**input != '\0') {  // Unknown characters
        token.lexeme[0] = **input;
        token.lexeme[1] = '\0';
        token.type = UNKNOWN;
        (*input)++;
    } else {
        token.lexeme[0] = '\0';  // End of input
        token.type = UNKNOWN;
    }

    return token;
}

void parse_input(const char *input) {
    printf("Parsing Input:\n");
    Token token;
    while (1) {
        token = next_token(&input);
        if (token.type == UNKNOWN && token.lexeme[0] == '\0') {
            break;  // End of input
        }
        print_token(token);
    }
}

int main() {
    const char *code_snippet = "int main() { float x = 2.0; if(x > 0) return 0; else return 1; }";
    printf("Code Snippet:\n%s\n\n", code_snippet);

    parse_input(code_snippet);
    return 0;
}