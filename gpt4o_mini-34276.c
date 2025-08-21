//GPT-4o-mini DATASET v1.0 Category: Syntax parsing ; Style: Alan Turing
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>

#define MAX_LINE_LENGTH 256
#define MAX_TOKEN_LENGTH 64
#define MAX_TOKENS 128

typedef enum {
    TOKEN_IDENTIFIER,
    TOKEN_NUMBER,
    TOKEN_OPERATOR,
    TOKEN_KEYWORD,
    TOKEN_UNKNOWN,
    TOKEN_END
} TokenType;

typedef struct {
    char value[MAX_TOKEN_LENGTH];
    TokenType type;
} Token;

const char* keywords[] = {
    "int", "float", "double", "char", "return", "if", "else", "for", "while", "void"
};

int check_keyword(const char* token) {
    for (int i = 0; i < sizeof(keywords) / sizeof(keywords[0]); i++) {
        if (strcmp(token, keywords[i]) == 0) {
            return 1;
        }
    }
    return 0;
}

TokenType identify_token(const char* token) {
    if (isalpha(token[0])) {
        if (check_keyword(token)) {
            return TOKEN_KEYWORD;
        }
        return TOKEN_IDENTIFIER;
    }
    if (isdigit(token[0])) {
        return TOKEN_NUMBER;
    }
    if (strchr("+-*/=<>!&|", token[0]) != NULL) {
        return TOKEN_OPERATOR;
    }
    return TOKEN_UNKNOWN;
}

void tokenize(const char* line, Token* tokens, int* token_count) {
    char* token;
    char* line_copy = strdup(line);
    char* delimiter = " \t\n";

    token = strtok(line_copy, delimiter);
    while (token != NULL) {
        TokenType type = identify_token(token);
        strncpy(tokens[*token_count].value, token, MAX_TOKEN_LENGTH);
        tokens[*token_count].type = type;
        (*token_count)++;
        token = strtok(NULL, delimiter);
    }
    free(line_copy);
}

void print_tokens(Token* tokens, int token_count) {
    printf("Tokens:\n");
    for (int i = 0; i < token_count; i++) {
        printf("Value: %s, Type: ", tokens[i].value);
        switch (tokens[i].type) {
            case TOKEN_IDENTIFIER:
                printf("IDENTIFIER\n");
                break;
            case TOKEN_NUMBER:
                printf("NUMBER\n");
                break;
            case TOKEN_OPERATOR:
                printf("OPERATOR\n");
                break;
            case TOKEN_KEYWORD:
                printf("KEYWORD\n");
                break;
            case TOKEN_UNKNOWN:
            default:
                printf("UNKNOWN\n");
                break;
        }
    }
}

void parse_file(const char* filename) {
    FILE* file = fopen(filename, "r");
    if (!file) {
        perror("Error opening file");
        return;
    }
    
    char line[MAX_LINE_LENGTH];
    Token tokens[MAX_TOKENS];
    int token_count;

    while (fgets(line, sizeof(line), file)) {
        token_count = 0;
        tokenize(line, tokens, &token_count);
        print_tokens(tokens, token_count);
    }

    fclose(file);
}

int main(int argc, char* argv[]) {
    if (argc < 2) {
        printf("Usage: %s <filename>\n", argv[0]);
        return EXIT_FAILURE;
    }

    parse_file(argv[1]);
    return EXIT_SUCCESS;
}