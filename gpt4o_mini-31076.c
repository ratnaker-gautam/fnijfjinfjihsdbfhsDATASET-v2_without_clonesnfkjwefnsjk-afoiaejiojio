//GPT-4o-mini DATASET v1.0 Category: Syntax parsing ; Style: brave
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>

#define MAX_LINE_LENGTH 100
#define MAX_TOKEN_LENGTH 20
#define MAX_TOKENS 50

typedef enum {
    TOKEN_KEYWORD,
    TOKEN_IDENTIFIER,
    TOKEN_NUMBER,
    TOKEN_OPERATOR,
    TOKEN_SEMICOLON,
    TOKEN_UNKNOWN
} TokenType;

typedef struct {
    char value[MAX_TOKEN_LENGTH];
    TokenType type;
} Token;

void trim_whitespace(char *str) {
    char *end;
    while (isspace(*str)) str++;
    if (*str == 0) return;
    end = str + strlen(str) - 1;
    while (end > str && isspace(*end)) end--;
    *(end + 1) = '\0';
}

void tokenize_line(char *line, Token tokens[], int *token_count) {
    char *token_str = strtok(line, " ");
    while (token_str != NULL) {
        trim_whitespace(token_str);
        if (strcmp(token_str, "int") == 0 || strcmp(token_str, "return") == 0 ||
            strcmp(token_str, "if") == 0 || strcmp(token_str, "else") == 0) {
            tokens[*token_count].type = TOKEN_KEYWORD;
        } else if (isdigit(token_str[0])) {
            tokens[*token_count].type = TOKEN_NUMBER;
        } else if (isalpha(token_str[0])) {
            tokens[*token_count].type = TOKEN_IDENTIFIER;
        } else if (strchr("+-*/=;{}", token_str[0])) {
            if (token_str[strlen(token_str)-1] == ';') {
                tokens[*token_count].type = TOKEN_SEMICOLON;
                token_str[strlen(token_str)-1] = '\0'; // Remove the semicolon for value
            } else {
                tokens[*token_count].type = TOKEN_OPERATOR;
            }
        } else {
            tokens[*token_count].type = TOKEN_UNKNOWN;
        }
        strncpy(tokens[*token_count].value, token_str, MAX_TOKEN_LENGTH);
        tokens[*token_count].value[MAX_TOKEN_LENGTH - 1] = '\0'; // Ensure null-terminated
        (*token_count)++;
        token_str = strtok(NULL, " ");
    }
}

void print_tokens(Token tokens[], int token_count) {
    for (int i = 0; i < token_count; i++) {
        printf("Token: '%s', Type: ", tokens[i].value);
        switch (tokens[i].type) {
            case TOKEN_KEYWORD: printf("Keyword\n"); break;
            case TOKEN_IDENTIFIER: printf("Identifier\n"); break;
            case TOKEN_NUMBER: printf("Number\n"); break;
            case TOKEN_OPERATOR: printf("Operator\n"); break;
            case TOKEN_SEMICOLON: printf("Semicolon\n"); break;
            case TOKEN_UNKNOWN: printf("Unknown\n"); break;
        }
    }
}

int main() {
    char line[MAX_LINE_LENGTH];
    Token tokens[MAX_TOKENS];
    int token_count;

    printf("Enter C code line (finish with EOF):\n");
    while (fgets(line, sizeof(line), stdin)) {
        token_count = 0;
        tokenize_line(line, tokens, &token_count);
        print_tokens(tokens, token_count);
    }
    
    return 0;
}