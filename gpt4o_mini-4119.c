//GPT-4o-mini DATASET v1.0 Category: Syntax parsing ; Style: all-encompassing
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>

#define MAX_LINE_LEN 1024
#define MAX_TOKEN_LEN 64
#define TOKEN_COUNT 4

typedef enum {
    TOKEN_IF,
    TOKEN_ELSE,
    TOKEN_WHILE,
    TOKEN_ID,
    TOKEN_NUM,
    TOKEN_OP,
    TOKEN_PAREN_OPEN,
    TOKEN_PAREN_CLOSE,
    TOKEN_SEMICOLON,
    TOKEN_UNKNOWN
} TokenType;

typedef struct {
    TokenType type;
    char value[MAX_TOKEN_LEN];
} Token;

void init_token(Token *token, TokenType type, const char *value) {
    token->type = type;
    strncpy(token->value, value, MAX_TOKEN_LEN);
}

int is_keyword(const char *word) {
    if (strcmp(word, "if") == 0) return TOKEN_IF;
    if (strcmp(word, "else") == 0) return TOKEN_ELSE;
    if (strcmp(word, "while") == 0) return TOKEN_WHILE;
    return TOKEN_UNKNOWN;
}

TokenType classify_token(const char *token) {
    if (isdigit(token[0])) return TOKEN_NUM;
    if (isalpha(token[0])) {
        int keyword = is_keyword(token);
        if (keyword != TOKEN_UNKNOWN) return (TokenType)keyword;
        return TOKEN_ID;
    }
    if (strcmp(token, "(") == 0) return TOKEN_PAREN_OPEN;
    if (strcmp(token, ")") == 0) return TOKEN_PAREN_CLOSE;
    if (strcmp(token, ";") == 0) return TOKEN_SEMICOLON;
    return TOKEN_OP; // Treat any other single characters as operators
}

void tokenize_line(const char *line, Token *tokens, int *token_count) {
    const char *ptr = line;
    char current_token[MAX_TOKEN_LEN];
    int index = 0;

    while (*ptr) {
        if (isspace(*ptr)) {
            ptr++;
            continue;
        }
        
        if (*ptr == ';' || *ptr == '(' || *ptr == ')') {
            if (index > 0) {
                current_token[index] = '\0';
                init_token(&tokens[(*token_count)++], classify_token(current_token), current_token);
                index = 0;
            }
            current_token[0] = *ptr;
            current_token[1] = '\0';
            init_token(&tokens[(*token_count)++], classify_token(current_token), current_token);
            ptr++;
            continue;
        }
        
        current_token[index++] = *ptr++;
        if (index >= MAX_TOKEN_LEN - 1) {
            current_token[index] = '\0';
            init_token(&tokens[(*token_count)++], classify_token(current_token), current_token);
            index = 0; // Reset for next token
        }
    }
    
    if (index > 0) {
        current_token[index] = '\0';
        init_token(&tokens[(*token_count)++], classify_token(current_token), current_token);
    }
}

void print_tokens(Token *tokens, int token_count) {
    for (int i = 0; i < token_count; i++) {
        printf("Token type: %d, value: %s\n", tokens[i].type, tokens[i].value);
    }
}

int main() {
    FILE *file = fopen("sample.c", "r");
    if (!file) {
        fprintf(stderr, "Could not open file.\n");
        return 1;
    }
    
    char line[MAX_LINE_LEN];
    Token tokens[MAX_LINE_LEN];
    int token_count;
    
    while (fgets(line, sizeof(line), file)) {
        token_count = 0;
        tokenize_line(line, tokens, &token_count);
        print_tokens(tokens, token_count);
    }
    
    fclose(file);
    return 0;
}