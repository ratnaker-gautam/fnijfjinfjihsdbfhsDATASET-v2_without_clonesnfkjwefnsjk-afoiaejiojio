//GPT-4o-mini DATASET v1.0 Category: Syntax parsing ; Style: thoughtful
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>

#define MAX_LINE_LENGTH 256
#define MAX_TOKEN_LENGTH 64
#define MAX_IDENTIFIER_LENGTH 128

typedef enum {
    TOKEN_KEYWORD,
    TOKEN_IDENTIFIER,
    TOKEN_NUMBER,
    TOKEN_OPERATOR,
    TOKEN_PUNCTUATOR,
    TOKEN_UNKNOWN
} TokenType;

typedef struct {
    TokenType type;
    char value[MAX_TOKEN_LENGTH];
} Token;

const char* keywords[] = {
    "int", "float", "double", "char", "if", "else", "while", "for", "return", "void", NULL
};

int is_keyword(const char* word) {
    for (int i = 0; keywords[i] != NULL; i++) {
        if (strcmp(word, keywords[i]) == 0) {
            return 1;  // It's a keyword
        }
    }
    return 0;  // Not a keyword
}

int is_operator(char c) {
    return (c == '+' || c == '-' || c == '*' || c == '/' || c == '=' || c == '>' || c == '<' || c == '&' || c == '|');
}

int is_punctuator(char c) {
    return (c == ';' || c == ',' || c == '(' || c == ')' || c == '{' || c == '}');
}

void print_token(Token token) {
    switch (token.type) {
        case TOKEN_KEYWORD:
            printf("Keyword: %s\n", token.value);
            break;
        case TOKEN_IDENTIFIER:
            printf("Identifier: %s\n", token.value);
            break;
        case TOKEN_NUMBER:
            printf("Number: %s\n", token.value);
            break;
        case TOKEN_OPERATOR:
            printf("Operator: %s\n", token.value);
            break;
        case TOKEN_PUNCTUATOR:
            printf("Punctuator: %s\n", token.value);
            break;
        default:
            printf("Unknown token: %s\n", token.value);
            break;
    }
}

void tokenize(const char* line) {
    char buffer[MAX_IDENTIFIER_LENGTH];
    int index = 0;
    size_t line_length = strlen(line);

    for (size_t i = 0; i < line_length; i++) {
        if (isspace(line[i])) {
            continue;  // Skip whitespace
        }
        
        if (is_operator(line[i])) {
            // Handle operator
            Token token;
            token.type = TOKEN_OPERATOR;
            snprintf(token.value, MAX_TOKEN_LENGTH, "%c", line[i]);
            print_token(token);
        } else if (is_punctuator(line[i])) {
            // Handle punctuator
            Token token;
            token.type = TOKEN_PUNCTUATOR;
            snprintf(token.value, MAX_TOKEN_LENGTH, "%c", line[i]);
            print_token(token);
        } else if (isdigit(line[i])) {
            // Handle number
            while (isdigit(line[i]) && i < line_length) {
                buffer[index++] = line[i++];
            }
            buffer[index] = '\0'; 
            i--; // Decrement to adjust for loop increment
            Token token;
            token.type = TOKEN_NUMBER;
            strncpy(token.value, buffer, MAX_TOKEN_LENGTH);
            print_token(token);
            index = 0; // Reset index
        } else if (isalpha(line[i]) || line[i] == '_') {
            // Handle identifier or keyword
            while (isalnum(line[i]) || line[i] == '_') {
                buffer[index++] = line[i++];
            }
            buffer[index] = '\0';
            Token token;
            if (is_keyword(buffer)) {
                token.type = TOKEN_KEYWORD;
            } else {
                token.type = TOKEN_IDENTIFIER;
            }
            strncpy(token.value, buffer, MAX_TOKEN_LENGTH);
            print_token(token);
            index = 0; // Reset index
            i--; // Decrement to adjust for loop increment
        } else {
            // Unknown character
            Token token;
            token.type = TOKEN_UNKNOWN;
            snprintf(token.value, MAX_TOKEN_LENGTH, "%c", line[i]);
            print_token(token);
        }
    }
}

int main() {
    char line[MAX_LINE_LENGTH];

    printf("C Syntax Tokenizer - Enter lines of C code (type 'exit' to quit):\n");

    while (1) {
        printf("> ");
        fgets(line, MAX_LINE_LENGTH, stdin);
        
        // Remove newline character
        line[strcspn(line, "\n")] = 0;

        // Exit condition
        if (strcmp(line, "exit") == 0) {
            break;
        }

        tokenize(line);
    }

    return 0;
}