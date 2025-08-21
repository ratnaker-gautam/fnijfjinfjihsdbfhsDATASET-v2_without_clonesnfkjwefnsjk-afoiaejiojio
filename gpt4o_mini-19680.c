//GPT-4o-mini DATASET v1.0 Category: Syntax parsing ; Style: optimized
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>

#define MAX_TOKEN_LENGTH 100
#define MAX_LINE_LENGTH 256
#define MAX_NUM_TOKENS 100

typedef enum {
    TOKEN_KEYWORD,
    TOKEN_IDENTIFIER,
    TOKEN_NUMBER,
    TOKEN_OPERATOR,
    TOKEN_PUNCTUATION,
    TOKEN_STRING,
    TOKEN_UNKNOWN
} TokenType;

typedef struct {
    char lexeme[MAX_TOKEN_LENGTH];
    TokenType type;
} Token;

const char *keywords[] = {
    "int", "float", "if", "else", "for", "while", "return", "void", NULL
};

int is_keyword(const char *lexeme) {
    for (int i = 0; keywords[i] != NULL; i++) {
        if (strcmp(lexeme, keywords[i]) == 0) {
            return 1;
        }
    }
    return 0;
}

void to_lower(char *str) {
    for (int i = 0; str[i]; i++) {
        str[i] = tolower(str[i]);
    }
}

TokenType classify_token(const char *lexeme) {
    if (is_keyword(lexeme)) {
        return TOKEN_KEYWORD;
    }
    if (isdigit(lexeme[0])) {
        return TOKEN_NUMBER;
    }
    if (lexeme[0] == '"') {
        return TOKEN_STRING;
    }
    if (isalpha(lexeme[0]) || lexeme[0] == '_') {
        return TOKEN_IDENTIFIER;
    }
    if (strchr("+-*/%=&|<>!?", lexeme[0]) != NULL) {
        return TOKEN_OPERATOR;
    }
    if (strchr("(){}[],;", lexeme[0]) != NULL) {
        return TOKEN_PUNCTUATION;
    }
    return TOKEN_UNKNOWN;
}

void tokenize_line(const char *line, Token tokens[], int *token_count) {
    const char *delimiters = " \t\n";
    char *temp_line = strdup(line);
    char *token_str = strtok(temp_line, delimiters);
    
    *token_count = 0;
    while (token_str != NULL && *token_count < MAX_NUM_TOKENS) {
        Token token;
        strncpy(token.lexeme, token_str, MAX_TOKEN_LENGTH);
        token.lexeme[MAX_TOKEN_LENGTH-1] = '\0'; // Null-terminate
        token.type = classify_token(token.lexeme);
        tokens[*token_count] = token;
        (*token_count)++;
        token_str = strtok(NULL, delimiters);
    }
    
    free(temp_line);
}

void print_tokens(const Token tokens[], int token_count) {
    printf("Tokens:\n");
    for (int i = 0; i < token_count; i++) {
        printf("Lexeme: %-15s Type: ", tokens[i].lexeme);
        switch (tokens[i].type) {
            case TOKEN_KEYWORD:      printf("Keyword\n"); break;
            case TOKEN_IDENTIFIER:   printf("Identifier\n"); break;
            case TOKEN_NUMBER:       printf("Number\n"); break;
            case TOKEN_OPERATOR:     printf("Operator\n"); break;
            case TOKEN_PUNCTUATION:  printf("Punctuation\n"); break;
            case TOKEN_STRING:       printf("String\n"); break;
            default:                 printf("Unknown\n");
        }
    }
}

int main() {
    char line[MAX_LINE_LENGTH];
    Token tokens[MAX_NUM_TOKENS];
    int token_count;

    printf("Enter a line of C code:\n");
    if (fgets(line, sizeof(line), stdin) != NULL) {
        tokenize_line(line, tokens, &token_count);
        print_tokens(tokens, token_count);
    } else {
        fprintf(stderr, "Error reading input.\n");
    }
    
    return 0;
}