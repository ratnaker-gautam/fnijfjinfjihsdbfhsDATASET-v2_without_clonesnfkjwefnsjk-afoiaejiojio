//GPT-4o-mini DATASET v1.0 Category: Syntax parsing ; Style: inquisitive
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_LINE_LENGTH 256
#define MAX_TOKEN_LENGTH 64
#define MAX_NUM_TOKENS 100

typedef enum {
    TOKEN_IDENTIFIER,
    TOKEN_OPERATOR,
    TOKEN_NUMBER,
    TOKEN_KEYWORD,
    TOKEN_PUNCTUATION,
    TOKEN_UNKNOWN
} TokenType;

typedef struct {
    char value[MAX_TOKEN_LENGTH];
    TokenType type;
} Token;

void tokenize_line(const char *line, Token *tokens, int *token_count) {
    char *token = strtok(line, " ");
    while (token != NULL && *token_count < MAX_NUM_TOKENS) {
        // Determine token type
        TokenType type = TOKEN_UNKNOWN;
        if (strcmp(token, "int") == 0 || strcmp(token, "float") == 0 || 
            strcmp(token, "return") == 0 || strcmp(token, "if") == 0 ||
            strcmp(token, "else") == 0) {
            type = TOKEN_KEYWORD;
        } else if (strcmp(token, "+") == 0 || strcmp(token, "-") == 0 ||
                   strcmp(token, "*") == 0 || strcmp(token, "/") == 0) {
            type = TOKEN_OPERATOR;
        } else if (isdigit(token[0])) {
            type = TOKEN_NUMBER;
        } else if (isalpha(token[0]) || token[0] == '_') {
            type = TOKEN_IDENTIFIER;
        } else {
            type = TOKEN_PUNCTUATION;
        }

        // Store token
        strncpy(tokens[*token_count].value, token, MAX_TOKEN_LENGTH);
        tokens[*token_count].type = type;
        (*token_count)++;

        // Get next token
        token = strtok(NULL, " ");
    }
}

void print_token(const Token token) {
    const char *type_name;

    switch (token.type) {
        case TOKEN_IDENTIFIER: type_name = "Identifier"; break;
        case TOKEN_OPERATOR: type_name = "Operator"; break;
        case TOKEN_NUMBER: type_name = "Number"; break;
        case TOKEN_KEYWORD: type_name = "Keyword"; break;
        case TOKEN_PUNCTUATION: type_name = "Punctuation"; break;
        default: type_name = "Unknown"; break;
    }

    printf("Token: %-15s Type: %s\n", token.value, type_name);
}

void parse_code(const char *filename) {
    FILE *file = fopen(filename, "r");
    if (file == NULL) {
        fprintf(stderr, "Error: Could not open file %s\n", filename);
        return;
    }

    char line[MAX_LINE_LENGTH];
    Token tokens[MAX_NUM_TOKENS];
    int token_count = 0;

    while (fgets(line, sizeof(line), file) != NULL) {
        token_count = 0; // Reset token count for each line
        tokenize_line(line, tokens, &token_count);

        // Print tokens for the current line
        for (int i = 0; i < token_count; i++) {
            print_token(tokens[i]);
        }
    }

    fclose(file);
}

int main(int argc, char *argv[]) {
    if (argc < 2) {
        fprintf(stderr, "Usage: %s <source-code-file.c>\n", argv[0]);
        return EXIT_FAILURE;
    }

    parse_code(argv[1]);
    return EXIT_SUCCESS;
}