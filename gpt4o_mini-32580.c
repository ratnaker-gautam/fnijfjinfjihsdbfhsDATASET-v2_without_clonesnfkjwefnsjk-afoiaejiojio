//GPT-4o-mini DATASET v1.0 Category: Syntax parsing ; Style: Dennis Ritchie
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>

#define MAX_TOKEN_LENGTH 100
#define MAX_TOKENS 1000

typedef enum {
    TOKEN_IDENTIFIER,
    TOKEN_NUMBER,
    TOKEN_OPERATOR,
    TOKEN_PUNCTUATION,
    TOKEN_KEYWORD,
    TOKEN_UNKNOWN
} TokenType;

typedef struct {
    char text[MAX_TOKEN_LENGTH];
    TokenType type;
} Token;

const char* keywords[] = {
    "int", "return", "if", "else", "while", "for", "void", "break", "continue", "switch", "case"
};
const int keyword_count = sizeof(keywords) / sizeof(keywords[0]);

int is_keyword(const char* word) {
    for (int i = 0; i < keyword_count; i++) {
        if (strcmp(word, keywords[i]) == 0) {
            return 1;
        }
    }
    return 0;
}

TokenType determine_token_type(char* token) {
    if (is_keyword(token)) {
        return TOKEN_KEYWORD;
    }
    if (isdigit(token[0])) {
        return TOKEN_NUMBER;
    }
    if (isalpha(token[0])) {
        return TOKEN_IDENTIFIER;
    }
    if (strchr("+-*/=;", token[0])) {
        return TOKEN_OPERATOR;
    }
    return TOKEN_UNKNOWN;
}

void tokenize(const char* code, Token tokens[], int* token_count) {
    char temp_token[MAX_TOKEN_LENGTH];
    int temp_index = 0;

    for (int i = 0; code[i] != '\0'; i++) {
        char current_char = code[i];

        if (isspace(current_char)) {
            if (temp_index > 0) {
                temp_token[temp_index] = '\0';
                Token new_token;
                strcpy(new_token.text, temp_token);
                new_token.type = determine_token_type(temp_token);
                tokens[(*token_count)++] = new_token;
                temp_index = 0;
            }
        } else if (current_char == ';' || current_char == ',' || current_char == '(' || current_char == ')' || current_char == '{' || current_char == '}') {
            if (temp_index > 0) {
                temp_token[temp_index] = '\0';
                Token new_token;
                strcpy(new_token.text, temp_token);
                new_token.type = determine_token_type(temp_token);
                tokens[(*token_count)++] = new_token;
                temp_index = 0;
            }
            Token punctuation_token;
            punctuation_token.text[0] = current_char;
            punctuation_token.text[1] = '\0';
            punctuation_token.type = TOKEN_PUNCTUATION;
            tokens[(*token_count)++] = punctuation_token;
        } else {
            temp_token[temp_index++] = current_char;
        }
    }

    if (temp_index > 0) {
        temp_token[temp_index] = '\0';
        Token new_token;
        strcpy(new_token.text, temp_token);
        new_token.type = determine_token_type(temp_token);
        tokens[(*token_count)++] = new_token;
    }
}

void print_tokens(Token tokens[], int token_count) {
    printf("Tokens:\n");
    for (int i = 0; i < token_count; i++) {
        printf("Token: '%s' Type: %d\n", tokens[i].text, tokens[i].type);
    }
}

int main() {
    const char* code = "int main() { int x; for (int i = 0; i < 10; i++) { x = x + i; } return x; }";
    
    Token tokens[MAX_TOKENS];
    int token_count = 0;

    tokenize(code, tokens, &token_count);
    print_tokens(tokens, token_count);

    return 0;
}