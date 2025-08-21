//GPT-4o-mini DATASET v1.0 Category: Syntax parsing ; Style: detailed
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>

#define MAX_TOKENS 256
#define MAX_TOKEN_LENGTH 64

// Token types
typedef enum {
    TOKEN_IDENTIFIER,
    TOKEN_NUMBER,
    TOKEN_OPERATOR,
    TOKEN_KEYWORD,
    TOKEN_UNKNOWN,
    TOKEN_EOF
} TokenType;

// Structure to hold a token
typedef struct {
    char value[MAX_TOKEN_LENGTH];
    TokenType type;
} Token;

// List of keywords in C
const char *keywords[] = {
    "int", "float", "double", "char",
    "void", "return", "if", "else",
    "while", "for", "break", "continue"
};

int is_keyword(const char *token) {
    for (size_t i = 0; i < sizeof(keywords) / sizeof(keywords[0]); i++) {
        if (strcmp(token, keywords[i]) == 0) {
            return 1;
        }
    }
    return 0;
}

// Function to classify a token
Token classify_token(const char *token) {
    Token result;
    strcpy(result.value, token);
    
    if (isdigit(token[0])) {
        result.type = TOKEN_NUMBER;
    } else if (isalpha(token[0]) || token[0] == '_') {
        if (is_keyword(token)) {
            result.type = TOKEN_KEYWORD;
        } else {
            result.type = TOKEN_IDENTIFIER;
        }
    } else if (strchr("+-*/=<>!", token[0])) {
        result.type = TOKEN_OPERATOR;
    } else {
        result.type = TOKEN_UNKNOWN;
    }
    
    return result;
}

// Tokenization function
int tokenize(const char *line, Token tokens[]) {
    int token_count = 0;
    char token[MAX_TOKEN_LENGTH];
    int index = 0;
    
    for (int i = 0; i <= strlen(line); i++) {
        if (isspace(line[i]) || line[i] == '\0') {
            if (index > 0) {
                token[index] = '\0';
                tokens[token_count++] = classify_token(token);
                index = 0;
            }
        } else if (line[i] == ';' || line[i] == '(' || line[i] == ')' || line[i] == '{' || line[i] == '}') {
            if (index > 0) {
                token[index] = '\0';
                tokens[token_count++] = classify_token(token);
                index = 0;
            }
            token[0] = line[i];
            token[1] = '\0';
            tokens[token_count++] = classify_token(token);
        } else {
            token[index++] = line[i];
        }
    }
    
    return token_count;
}

// Function to display tokens
void display_tokens(Token tokens[], int token_count) {
    printf("Tokens:\n");
    for (int i = 0; i < token_count; i++) {
        printf("Value: %-12s Type: ", tokens[i].value);
        switch (tokens[i].type) {
            case TOKEN_IDENTIFIER: printf("IDENTIFIER"); break;
            case TOKEN_NUMBER: printf("NUMBER"); break;
            case TOKEN_OPERATOR: printf("OPERATOR"); break;
            case TOKEN_KEYWORD: printf("KEYWORD"); break;
            case TOKEN_UNKNOWN: printf("UNKNOWN"); break;
            case TOKEN_EOF: printf("EOF"); break;
        }
        printf("\n");
    }
}

int main() {
    char line[256];
    Token tokens[MAX_TOKENS];
    
    printf("Enter a line of C code (or 'exit' to quit):\n");
    while (1) {
        fgets(line, sizeof(line), stdin);
        if (strcmp(line, "exit\n") == 0) {
            break;
        }
        
        int token_count = tokenize(line, tokens);
        display_tokens(tokens, token_count);
        printf("\n");
    }
    
    return 0;
}