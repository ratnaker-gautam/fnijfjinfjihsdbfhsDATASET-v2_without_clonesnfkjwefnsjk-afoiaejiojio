//GPT-4o-mini DATASET v1.0 Category: Syntax parsing ; Style: optimized
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>

#define MAX_TOKEN_LEN 100
#define MAX_TOKENS 100

typedef enum {
    TOKEN_INTEGER, TOKEN_IDENTIFIER, TOKEN_OPERATOR, TOKEN_KEYWORD, TOKEN_LPAREN, 
    TOKEN_RPAREN, TOKEN_SEMICOLON, TOKEN_UNKNOWN, TOKEN_END
} TokenType;

typedef struct {
    TokenType type;
    char value[MAX_TOKEN_LEN];
} Token;

typedef struct {
    Token tokens[MAX_TOKENS];
    int count;
} TokenList;

void init_token_list(TokenList* list) {
    list->count = 0;
}

void add_token(TokenList* list, TokenType type, const char* value) {
    if (list->count < MAX_TOKENS) {
        list->tokens[list->count].type = type;
        strncpy(list->tokens[list->count].value, value, MAX_TOKEN_LEN);
        list->tokens[list->count].value[MAX_TOKEN_LEN - 1] = '\0'; // Null-terminate
        list->count++;
    } else {
        fprintf(stderr, "Token list limit exceeded!\n");
        exit(EXIT_FAILURE);
    }
}

int is_keyword(const char* word) {
    const char* keywords[] = {"int", "return", "if", "else", "while", "for", "break", "continue", "void", "float", NULL};
    for (int i = 0; keywords[i] != NULL; i++) {
        if (strcmp(word, keywords[i]) == 0) {
            return 1;
        }
    }
    return 0;
}

TokenType get_token_type(const char* token) {
    if (isdigit(token[0])) {
        return TOKEN_INTEGER;
    }
    
    if (isalpha(token[0])) {
        if (is_keyword(token)) {
            return TOKEN_KEYWORD;
        }
        return TOKEN_IDENTIFIER;
    }
    
    if (strchr("+-*/=<>!&|", token[0]) != NULL) {
        return TOKEN_OPERATOR;
    }
    
    if (token[0] == '(') {
        return TOKEN_LPAREN;
    }
    
    if (token[0] == ')') {
        return TOKEN_RPAREN;
    }
    
    if (token[0] == ';') {
        return TOKEN_SEMICOLON;
    }
    
    return TOKEN_UNKNOWN;
}

void tokenize(const char* input, TokenList* tokenList) {
    const char* start = input;
    while (*start) {
        while (isspace(*start)) start++; // Skip whitespace

        const char* end = start;
        while (*end && !isspace(*end) && 
               !(strchr("();+-*/=<>!", *end))) 
            end++;

        if (end > start) { // Found a token
            char token[MAX_TOKEN_LEN];
            strncpy(token, start, end - start);
            token[end - start] = '\0'; // Null-terminate

            TokenType type = get_token_type(token);
            add_token(tokenList, type, token);
        }

        // Handle single character tokens
        if (*end) {
            char single_token[2] = {*end, '\0'};
            TokenType type = get_token_type(single_token);
            add_token(tokenList, type, single_token);
        }

        start = end + 1; // Move to the next character
    }
    add_token(tokenList, TOKEN_END, ""); // Mark the end of tokenization
}

void print_tokens(const TokenList* tokenList) {
    for (int i = 0; i < tokenList->count; i++) {
        printf("Token: Type=%d, Value='%s'\n", tokenList->tokens[i].type, tokenList->tokens[i].value);
    }
}

int main() {
    const char* input = "int main() { int a = 10; float b = 3.14; if (a < b) return a; else return b; }";
    
    TokenList tokenList;
    init_token_list(&tokenList);
    
    tokenize(input, &tokenList);
    
    print_tokens(&tokenList);

    return 0;
}