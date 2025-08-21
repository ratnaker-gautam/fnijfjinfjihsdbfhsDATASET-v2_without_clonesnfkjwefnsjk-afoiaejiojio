//GPT-4o-mini DATASET v1.0 Category: Syntax parsing ; Style: active
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_TOKENS 100
#define TOKEN_LENGTH 50

typedef struct {
    char type[TOKEN_LENGTH];
    char value[TOKEN_LENGTH];
} Token;

Token tokens[MAX_TOKENS];
int token_count = 0;

// Function to print tokens
void print_tokens() {
    printf("Tokens:\n");
    for (int i = 0; i < token_count; i++) {
        printf("Type: %s, Value: %s\n", tokens[i].type, tokens[i].value);
    }
}

// Function to add token
void add_token(const char* type, const char* value) {
    if (token_count < MAX_TOKENS) {
        strncpy(tokens[token_count].type, type, TOKEN_LENGTH);
        strncpy(tokens[token_count].value, value, TOKEN_LENGTH);
        token_count++;
    } else {
        fprintf(stderr, "Token limit reached.\n");
    }
}

// Function to check if a character is a whitespace
int is_whitespace(char c) {
    return c == ' ' || c == '\n' || c == '\t';
}

// Function to tokenize input strings
void tokenize(const char* input) {
    const char* current = input;
    char buffer[TOKEN_LENGTH];
    int index = 0;

    while (*current) {
        if (is_whitespace(*current)) {
            current++;
            continue;
        }

        if (isalpha(*current)) {
            // Start with identifier/keyword
            index = 0;
            while (isalnum(*current) || *current == '_') {
                buffer[index++] = *current;
                current++;
            }
            buffer[index] = '\0';
            if (strcmp(buffer, "int") == 0 || strcmp(buffer, "return") == 0) {
                add_token("keyword", buffer);
            } else {
                add_token("identifier", buffer);
            }
        } else if (isdigit(*current)) {
            // Start with a number
            index = 0;
            while (isdigit(*current)) {
                buffer[index++] = *current;
                current++;
            }
            buffer[index] = '\0';
            add_token("number", buffer);
        } else {
            // Handle other characters (operators and symbols)
            switch (*current) {
                case ';':
                    add_token("delimiter", ";");
                    break;
                case '=':
                    add_token("operator", "=");
                    break;
                case '(':
                    add_token("lparen", "(");
                    break;
                case ')':
                    add_token("rparen", ")");
                    break;
                default:
                    printf("Unrecognized character: %c\n", *current);
            }
            current++;
        }
    }
}

// Main function to demonstrate tokenization
int main() {
    const char* code = "int main() { return 0; }";

    printf("Input Code:\n%s\n\n", code);
    
    tokenize(code);
    print_tokens();

    return 0;
}