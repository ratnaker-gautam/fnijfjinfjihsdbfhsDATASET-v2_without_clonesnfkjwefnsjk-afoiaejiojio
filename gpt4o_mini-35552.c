//GPT-4o-mini DATASET v1.0 Category: Syntax parsing ; Style: romantic
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_LINES 100
#define MAX_LENGTH 256

typedef enum {
    TOKEN_TYPE_KEYWORD,
    TOKEN_TYPE_IDENTIFIER,
    TOKEN_TYPE_OPERATOR,
    TOKEN_TYPE_LITERAL,
    TOKEN_TYPE_UNKNOWN
} TokenType;

typedef struct {
    char value[MAX_LENGTH];
    TokenType type;
} Token;

// A function to romantically describe a token's essence
const char* describe_token(const Token* token) {
    switch (token->type) {
        case TOKEN_TYPE_KEYWORD: 
            return "a mystical keyword adorning your code";
        case TOKEN_TYPE_IDENTIFIER: 
            return "a charming identifier, unique in its own way";
        case TOKEN_TYPE_OPERATOR: 
            return "an operator that dances between expressions";
        case TOKEN_TYPE_LITERAL: 
            return "a literal, embodying raw, unadulterated data";
        default: 
            return "an unknown wanderer in the world of syntax";
    }
}

// A function that parses and gives life to C code lines
void parse_line(const char* line) {
    char* token = strtok(line, " \n");
    
    while (token) {
        Token new_token;
        strcpy(new_token.value, token);

        // Assigning the type to our token 
        if (strcmp(token, "int") == 0 || strcmp(token, "float") == 0 || strcmp(token, "if") == 0 || strcmp(token, "else") == 0) {
            new_token.type = TOKEN_TYPE_KEYWORD;
        } else if (strchr(token, '(') || strchr(token, ')')) {
            new_token.type = TOKEN_TYPE_OPERATOR;
        } else if (isdigit(token[0])) {
            new_token.type = TOKEN_TYPE_LITERAL;
        } else {
            new_token.type = TOKEN_TYPE_IDENTIFIER;
        }

        // Romantic description of the token
        printf("Token found: '%s' - it's %s!\n", new_token.value, describe_token(&new_token));

        // Move to the next token
        token = strtok(NULL, " \n");
    }
}

// The heart of the program that wraps around each line of code 
void parse_code(const char* code[MAX_LINES], int line_count) {
    printf("As we embark on our journey through the lines of code...\n");
    for (int i = 0; i < line_count; i++) {
        printf("Upon encountering line %d: %s\n", i + 1, code[i]);
        parse_line(code[i]);
    }
    printf("And thus, we have traversed the dreamy landscape of C syntax...\n");
}

int main() {
    const char* code[MAX_LINES] = {
        "int main() {",
        "    int a = 5;",
        "    float b = 3.14;",
        "    if (a < b) {",
        "        a += 2;",
        "    } else {",
        "        a -= 1;",
        "    }",
        "    return 0;",
        "}",
        ""
    };

    int line_count = 10; // Number of lines to parse

    parse_code(code, line_count);
    
    return 0;
}