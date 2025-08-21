//GPT-4o-mini DATASET v1.0 Category: Syntax parsing ; Style: Claude Shannon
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
    TOKEN_PUNCTUATION,
    TOKEN_UNKNOWN
} TokenType;

typedef struct {
    char value[MAX_TOKEN_LENGTH];
    TokenType type;
} Token;

const char* keywords[] = {
    "int", "float", "char", "void", "return", "if", "else", "while", "for", "break", "continue"
};
const int num_keywords = sizeof(keywords) / sizeof(keywords[0]);

int is_keyword(const char* str) {
    for (int i = 0; i < num_keywords; i++) {
        if (strcmp(str, keywords[i]) == 0) {
            return 1;
        }
    }
    return 0;
}

void print_tokens(Token* tokens, int token_count) {
    printf("Tokenization Result:\n");
    for (int i = 0; i < token_count; i++) {
        switch (tokens[i].type) {
            case TOKEN_IDENTIFIER:
                printf("IDENTIFIER: %s\n", tokens[i].value);
                break;
            case TOKEN_NUMBER:
                printf("NUMBER: %s\n", tokens[i].value);
                break;
            case TOKEN_OPERATOR:
                printf("OPERATOR: %s\n", tokens[i].value);
                break;
            case TOKEN_KEYWORD:
                printf("KEYWORD: %s\n", tokens[i].value);
                break;
            case TOKEN_PUNCTUATION:
                printf("PUNCTUATION: %s\n", tokens[i].value);
                break;
            default:
                printf("UNKNOWN: %s\n", tokens[i].value);
                break;
        }
    }
}

int tokenize(const char* input, Token* tokens) {
    int token_count = 0;
    char current_token[MAX_TOKEN_LENGTH];
    int pos = 0;

    while (*input) {
        if (isspace(*input)) {
            input++;
            continue;
        }

        if (isalpha(*input) || *input == '_') {
            pos = 0;
            while (isalnum(*input) || *input == '_') {
                current_token[pos++] = *input++;
            }
            current_token[pos] = '\0';
            tokens[token_count].type = is_keyword(current_token) ? TOKEN_KEYWORD : TOKEN_IDENTIFIER;
            strcpy(tokens[token_count++].value, current_token);
        } else if (isdigit(*input)) {
            pos = 0;
            while (isdigit(*input)) {
                current_token[pos++] = *input++;
            }
            current_token[pos] = '\0';
            tokens[token_count].type = TOKEN_NUMBER;
            strcpy(tokens[token_count++].value, current_token);
        } else if (strchr("+-*/=<>!;", *input)) {
            pos = 0;
            current_token[pos++] = *input++;
            // Handle compound operators like += or ==, etc.
            if (*input == '=' || *input == '>' || *input == '<') {
                current_token[pos++] = *input++;
            }
            current_token[pos] = '\0';
            tokens[token_count].type = TOKEN_OPERATOR;
            strcpy(tokens[token_count++].value, current_token);
        } else if (strchr("()[],{}", *input)) {
            pos = 0;
            current_token[pos++] = *input++;
            current_token[pos] = '\0';
            tokens[token_count].type = TOKEN_PUNCTUATION;
            strcpy(tokens[token_count++].value, current_token);
        } else {
            current_token[0] = *input++;
            current_token[1] = '\0';
            tokens[token_count].type = TOKEN_UNKNOWN;
            strcpy(tokens[token_count++].value, current_token);
        }
    }
    return token_count;
}

int main() {
    char input[1024];
    Token tokens[MAX_TOKENS];

    printf("Enter C code to parse (end with Ctrl+D):\n");
    while (fgets(input, sizeof(input), stdin) != NULL) {
        // Remove newline character
        input[strcspn(input, "\n")] = 0;

        int token_count = tokenize(input, tokens);
        print_tokens(tokens, token_count);
        printf("\n");
    }

    return 0;
}