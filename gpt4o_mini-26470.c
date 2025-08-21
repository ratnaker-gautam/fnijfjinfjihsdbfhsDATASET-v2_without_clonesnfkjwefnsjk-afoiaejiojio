//GPT-4o-mini DATASET v1.0 Category: Syntax parsing ; Style: automated
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_LINE_LENGTH 256
#define MAX_TOKEN_LENGTH 64
#define MAX_TOKENS 100

typedef enum {
    TOKEN_KEYWORD,
    TOKEN_IDENTIFIER,
    TOKEN_NUMBER,
    TOKEN_OPERATOR,
    TOKEN_PUNCTUATION,
    TOKEN_UNKNOWN
} TokenType;

typedef struct {
    char value[MAX_TOKEN_LENGTH];
    TokenType type;
} Token;

void tokenize_line(const char *line, Token tokens[], int *token_count) {
    const char *delimiters = " \t\n";
    char *line_copy = strdup(line);
    char *token_str = strtok(line_copy, delimiters);
    
    while (token_str != NULL) {
        Token new_token;
        strcpy(new_token.value, token_str);
        
        // Determine token type
        if (strcmp(new_token.value, "int") == 0 || strcmp(new_token.value, "float") == 0 ||
            strcmp(new_token.value, "return") == 0 || strcmp(new_token.value, "if") == 0 ||
            strcmp(new_token.value, "else") == 0 || strcmp(new_token.value, "while") == 0) {
            new_token.type = TOKEN_KEYWORD;
        } else if (sscanf(new_token.value, "%lf", NULL) == 1) {
            new_token.type = TOKEN_NUMBER;
        } else if (strcspn(new_token.value, "+-*/=;(){}[]") < strlen(new_token.value)) {
            new_token.type = TOKEN_OPERATOR;
        } else if (isalpha(new_token.value[0])) {
            new_token.type = TOKEN_IDENTIFIER;
        } else {
            new_token.type = TOKEN_UNKNOWN;
        }
        
        tokens[(*token_count)++] = new_token;
        token_str = strtok(NULL, delimiters);
    }
    
    free(line_copy);
}

void print_tokens(Token tokens[], int token_count) {
    printf("Tokens:\n");
    for (int i = 0; i < token_count; ++i) {
        printf("Value: '%s', Type: ", tokens[i].value);
        switch (tokens[i].type) {
            case TOKEN_KEYWORD: printf("Keyword\n"); break;
            case TOKEN_IDENTIFIER: printf("Identifier\n"); break;
            case TOKEN_NUMBER: printf("Number\n"); break;
            case TOKEN_OPERATOR: printf("Operator\n"); break;
            case TOKEN_PUNCTUATION: printf("Punctuation\n"); break;
            default: printf("Unknown\n"); break;
        }
    }
}

void parse_file(const char *filename) {
    FILE *file = fopen(filename, "r");
    if (file == NULL) {
        perror("Error opening file");
        return;
    }

    char line[MAX_LINE_LENGTH];
    Token tokens[MAX_TOKENS];
    int token_count = 0;

    while (fgets(line, sizeof(line), file) != NULL) {
        tokenize_line(line, tokens, &token_count);
    }
    
    fclose(file);
    print_tokens(tokens, token_count);
}

int main(int argc, char *argv[]) {
    if (argc < 2) {
        fprintf(stderr, "Usage: %s <source_file.c>\n", argv[0]);
        return EXIT_FAILURE;
    }

    parse_file(argv[1]);
    return EXIT_SUCCESS;
}