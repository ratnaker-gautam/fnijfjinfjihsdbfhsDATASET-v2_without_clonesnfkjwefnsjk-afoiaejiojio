//GPT-4o-mini DATASET v1.0 Category: Syntax parsing ; Style: satisfied
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>

#define MAX_TOKENS 100
#define MAX_TOKEN_LENGTH 100

typedef enum {
    TOKEN_IDENTIFIER,
    TOKEN_NUMBER,
    TOKEN_OPERATOR,
    TOKEN_PUNCTUATOR,
    TOKEN_KEYWORD,
    TOKEN_UNKNOWN
} TokenType;

const char *keywords[] = {
    "int", "float", "return", "if", "else", "for", "while", "void"
};
const int num_keywords = sizeof(keywords) / sizeof(keywords[0]);

typedef struct {
    char value[MAX_TOKEN_LENGTH];
    TokenType type;
} Token;

Token tokens[MAX_TOKENS];
int token_count = 0;

void add_token(const char *value, TokenType type) {
    if (token_count >= MAX_TOKENS) {
        fprintf(stderr, "Error: Maximum token limit reached. Increase MAX_TOKENS.\n");
        return;
    }
    strncpy(tokens[token_count].value, value, MAX_TOKEN_LENGTH);
    tokens[token_count].value[MAX_TOKEN_LENGTH - 1] = '\0'; // null-terminate
    tokens[token_count].type = type;
    token_count++;
}

int is_keyword(const char *word) {
    for (int i = 0; i < num_keywords; i++) {
        if (strcmp(word, keywords[i]) == 0) {
            return 1;
        }
    }
    return 0;
}

void tokenize(const char *code) {
    const char *current = code;
    while (*current) {
        while (isspace(*current)) current++;

        if (isalpha(*current)) {
            const char *start = current;
            while (isalnum(*current) || *current == '_') current++;
            size_t length = current - start;
            char token[MAX_TOKEN_LENGTH];
            strncpy(token, start, length);
            token[length] = '\0'; // null-terminate

            if (is_keyword(token)) {
                add_token(token, TOKEN_KEYWORD);
            } else {
                add_token(token, TOKEN_IDENTIFIER);
            }

        } else if (isdigit(*current)) {
            const char *start = current;
            while (isdigit(*current)) current++;
            size_t length = current - start;
            char token[MAX_TOKEN_LENGTH];
            strncpy(token, start, length);
            token[length] = '\0'; // null-terminate
            add_token(token, TOKEN_NUMBER);

        } else if (strchr("+-*/=<>!&|;", *current)) {
            char token[2] = {*current, '\0'};
            add_token(token, TOKEN_OPERATOR);
            current++;

        } else if (strchr("(){}[],", *current)) {
            char token[2] = {*current, '\0'};
            add_token(token, TOKEN_PUNCTUATOR);
            current++;

        } else {
            char unknown[2] = {*current, '\0'};
            add_token(unknown, TOKEN_UNKNOWN);
            current++;
        }
    }
}

void print_tokens() {
    printf("Tokens:\n");
    for (int i = 0; i < token_count; i++) {
        const char *type_string;
        switch (tokens[i].type) {
            case TOKEN_IDENTIFIER: type_string = "Identifier"; break;
            case TOKEN_NUMBER: type_string = "Number"; break;
            case TOKEN_OPERATOR: type_string = "Operator"; break;
            case TOKEN_PUNCTUATOR: type_string = "Punctuator"; break;
            case TOKEN_KEYWORD: type_string = "Keyword"; break;
            default: type_string = "Unknown"; break;
        }
        printf("Type: %s Value: %s\n", type_string, tokens[i].value);
    }
}

int main() {
    const char *code = 
        "int main() { \n"
        "    int x = 10;\n"
        "    if (x > 0) {\n"
        "        return x;\n"
        "    } else {\n"
        "        return -x;\n"
        "    }\n"
        "}\n";

    tokenize(code);
    print_tokens();
    
    return 0;
}