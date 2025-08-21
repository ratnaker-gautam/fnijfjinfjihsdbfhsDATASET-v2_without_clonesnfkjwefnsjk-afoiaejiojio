//GPT-4o-mini DATASET v1.0 Category: Syntax parsing ; Style: ultraprecise
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>

#define MAX_LINE_LENGTH 256
#define MAX_TOKEN_LENGTH 64
#define MAX_TOKENS 100

typedef enum {
    TOKEN_KEYWORD,
    TOKEN_IDENTIFIER,
    TOKEN_NUMBER,
    TOKEN_SYMBOL,
    TOKEN_STRING,
    TOKEN_UNKNOWN
} TokenType;

typedef struct {
    char value[MAX_TOKEN_LENGTH];
    TokenType type;
} Token;

void tokenize_line(const char *line, Token *tokens, int *token_count) {
    char *str;
    char *token;
    int count = 0;

    str = strdup(line);
    token = strtok(str, " \t\n");

    while (token != NULL && count < MAX_TOKENS) {
        Token new_token;
        strcpy(new_token.value, token);
        
        // Determine token type based on simple rules
        if (isdigit(token[0])) {
            new_token.type = TOKEN_NUMBER;
        } else if (strcmp(token, "int") == 0 || strcmp(token, "return") == 0 || 
                   strcmp(token, "if") == 0 || strcmp(token, "else") == 0 || 
                   strcmp(token, "while") == 0) {
            new_token.type = TOKEN_KEYWORD;
        } else if (token[0] == '"' && token[strlen(token) - 1] == '"') {
            new_token.type = TOKEN_STRING;
        } else if (isalpha(token[0]) || token[0] == '_') {
            new_token.type = TOKEN_IDENTIFIER;
        } else {
            new_token.type = TOKEN_SYMBOL;
        }

        tokens[count++] = new_token;
        token = strtok(NULL, " \t\n");
    }

    *token_count = count;
    free(str);
}

void print_tokens(const Token *tokens, int token_count) {
    printf("Tokens:\n");
    for (int i = 0; i < token_count; i++) {
        const char *type;
        switch (tokens[i].type) {
            case TOKEN_KEYWORD:   type = "KEYWORD"; break;
            case TOKEN_IDENTIFIER: type = "IDENTIFIER"; break;
            case TOKEN_NUMBER:     type = "NUMBER"; break;
            case TOKEN_STRING:     type = "STRING"; break;
            case TOKEN_SYMBOL:     type = "SYMBOL"; break;
            default:              type = "UNKNOWN"; break;
        }
        printf("Type: %s, Value: %s\n", type, tokens[i].value);
    }
}

void parse_file(const char *filename) {
    FILE *file = fopen(filename, "r");
    if (!file) {
        fprintf(stderr, "Could not open file %s\n", filename);
        return;
    }

    char line[MAX_LINE_LENGTH];
    Token tokens[MAX_TOKENS];
    int token_count = 0;

    while (fgets(line, sizeof(line), file)) {
        tokenize_line(line, tokens, &token_count);
        print_tokens(tokens, token_count);
        token_count = 0; // Reset token count for the next line
    }

    fclose(file);
}

int main(int argc, char *argv[]) {
    if (argc != 2) {
        fprintf(stderr, "Usage: %s <filename>\n", argv[0]);
        return EXIT_FAILURE;
    }

    parse_file(argv[1]);

    return EXIT_SUCCESS;
}