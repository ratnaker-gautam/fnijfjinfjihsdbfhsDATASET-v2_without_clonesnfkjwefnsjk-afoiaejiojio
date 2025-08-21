//GPT-4o-mini DATASET v1.0 Category: Syntax parsing ; Style: innovative
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>

#define MAX_TOKENS 100
#define MAX_TOKEN_LENGTH 64

typedef enum {
    TOKEN_IDENTIFIER,
    TOKEN_NUMBER,
    TOKEN_SYMBOL,
    TOKEN_KEYWORD,
    TOKEN_UNKNOWN,
    TOKEN_EOF
} TokenType;

typedef struct {
    TokenType type;
    char value[MAX_TOKEN_LENGTH];
} Token;

const char *keywords[] = {
    "int", "float", "if", "else", "while", "return", "void", NULL
};

int is_keyword(const char *word) {
    for (int i = 0; keywords[i] != NULL; i++) {
        if (strcmp(word, keywords[i]) == 0) {
            return 1;
        }
    }
    return 0;
}

void print_token(Token token) {
    switch (token.type) {
        case TOKEN_IDENTIFIER:
            printf("Identifier: %s\n", token.value);
            break;
        case TOKEN_NUMBER:
            printf("Number: %s\n", token.value);
            break;
        case TOKEN_SYMBOL:
            printf("Symbol: %s\n", token.value);
            break;
        case TOKEN_KEYWORD:
            printf("Keyword: %s\n", token.value);
            break;
        case TOKEN_UNKNOWN:
            printf("Unknown: %s\n", token.value);
            break;
        case TOKEN_EOF:
            printf("End of File\n");
            break;
    }
}

void tokenize(char *source) {
    Token tokens[MAX_TOKENS];
    int token_count = 0;
    char *ptr = strtok(source, " \n\t");

    while (ptr != NULL) {
        Token token;
        if (isdigit(ptr[0])) {
            token.type = TOKEN_NUMBER;
        } else if (isalpha(ptr[0])) {
            if (is_keyword(ptr)) {
                token.type = TOKEN_KEYWORD;
            } else {
                token.type = TOKEN_IDENTIFIER;
            }
        } else {
            token.type = TOKEN_SYMBOL;
        }

        strncpy(token.value, ptr, MAX_TOKEN_LENGTH);
        token.value[MAX_TOKEN_LENGTH - 1] = '\0'; // Ensure null-termination
        tokens[token_count++] = token;
        ptr = strtok(NULL, " \n\t");

        if (token_count >= MAX_TOKENS) {
            break; // Prevent overflow
        }
    }

    // Add EOF token
    tokens[token_count].type = TOKEN_EOF;
    token_count++;

    // Print tokens
    for (int i = 0; i < token_count; i++) {
        print_token(tokens[i]);
    }
}

int main() {
    char source_code[] = 
        "int main() {\n"
        "    int a = 5;\n"
        "    float b = 3.14;\n"
        "    if (a > 0) {\n"
        "        return a;\n"
        "    } else {\n"
        "        return 0;\n"
        "    }\n"
        "}\n";

    printf("Tokenizing source code:\n\n");
    tokenize(source_code);

    return 0;
}