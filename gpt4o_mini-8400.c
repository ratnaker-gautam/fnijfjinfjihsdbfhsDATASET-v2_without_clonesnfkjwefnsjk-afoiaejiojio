//GPT-4o-mini DATASET v1.0 Category: Syntax parsing ; Style: modular
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>

#define MAX_TOKEN_SIZE 64
#define MAX_NUM_TOKENS 128

typedef enum {
    TOKEN_TYPE_IDENTIFIER,
    TOKEN_TYPE_NUMBER,
    TOKEN_TYPE_OPERATOR,
    TOKEN_TYPE_KEYWORD,
    TOKEN_TYPE_SEMICOLON,
    TOKEN_TYPE_UNKNOWN
} TokenType;

typedef struct {
    char value[MAX_TOKEN_SIZE];
    TokenType type;
} Token;

void init_token(Token *token, const char *value, TokenType type) {
    strncpy(token->value, value, MAX_TOKEN_SIZE);
    token->type = type;
}

int is_keyword(const char *token) {
    const char *keywords[] = {"int", "float", "return", "if", "else", "while", "for", "void", NULL};
    for(int i = 0; keywords[i] != NULL; i++) {
        if(strcmp(token, keywords[i]) == 0) {
            return 1;
        }
    }
    return 0;
}

TokenType identify_token_type(const char *token) {
    if(isdigit(token[0])) {
        return TOKEN_TYPE_NUMBER;
    } else if(isalpha(token[0]) || token[0] == '_') {
        if(is_keyword(token)) {
            return TOKEN_TYPE_KEYWORD;
        }
        return TOKEN_TYPE_IDENTIFIER;
    } else if(strcmp(token, ";") == 0) {
        return TOKEN_TYPE_SEMICOLON;
    } else if(strchr("+-*/=<>!", token[0]) != NULL) {
        return TOKEN_TYPE_OPERATOR;
    }
    return TOKEN_TYPE_UNKNOWN;
}

int tokenize(const char *source, Token *tokens) {
    int token_count = 0;

    const char *delimiters = " ,;\n\t(){}[]";
    char *source_copy = strdup(source); // Duplicate the source for tokenizing
    char *token = strtok(source_copy, delimiters);
    
    while(token != NULL && token_count < MAX_NUM_TOKENS) {
        TokenType type = identify_token_type(token);
        init_token(&tokens[token_count], token, type);
        token_count++;
        token = strtok(NULL, delimiters);
    }

    free(source_copy);
    return token_count;
}

void print_tokens(Token *tokens, int token_count) {
    printf("Tokens:\n");
    for(int i = 0; i < token_count; i++) {
        printf("Value: %s, Type: %d\n", tokens[i].value, tokens[i].type);
    }
}

void parse_expression(const char *expression) {
    Token tokens[MAX_NUM_TOKENS];
    int token_count = tokenize(expression, tokens);
    print_tokens(tokens, token_count);
}

int main() {
    const char *source_code = "int main() { return 0; }";

    printf("Parsing source code:\n%s\n\n", source_code);
    parse_expression(source_code);

    return 0;
}