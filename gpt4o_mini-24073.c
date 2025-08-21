//GPT-4o-mini DATASET v1.0 Category: Syntax parsing ; Style: futuristic
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>

#define MAX_TOKENS 100
#define MAX_TOKEN_LENGTH 32

enum TokenType {
    TOKEN_KEYWORD,
    TOKEN_IDENTIFIER,
    TOKEN_CONSTANT,
    TOKEN_OPERATOR,
    TOKEN_SYMBOL,
    TOKEN_UNKNOWN
};

const char* keywords[] = {
    "int", "float", "char", "return", "if", "else", "while", "for", "break", "continue"
};
const int keyword_count = sizeof(keywords) / sizeof(char*);

struct Token {
    char value[MAX_TOKEN_LENGTH];
    enum TokenType type;
};

struct Token tokens[MAX_TOKENS];
int token_count = 0;

void add_token(const char* value, enum TokenType type) {
    if (token_count < MAX_TOKENS) {
        strncpy(tokens[token_count].value, value, MAX_TOKEN_LENGTH - 1);
        tokens[token_count].value[MAX_TOKEN_LENGTH - 1] = '\0';
        tokens[token_count].type = type;
        token_count++;
    } else {
        printf("Maximum token limit reached\n");
    }
}

int is_keyword(const char* value) {
    for (int i = 0; i < keyword_count; i++) {
        if (strcmp(value, keywords[i]) == 0) {
            return 1; 
        }
    }
    return 0; 
}

enum TokenType determine_type(const char* value) {
    if (is_keyword(value)) {
        return TOKEN_KEYWORD;
    }
    if (isdigit(value[0]) || (value[0] == '-' && isdigit(value[1]))) {
        return TOKEN_CONSTANT;
    }
    if (isalpha(value[0]) || value[0] == '_') {
        return TOKEN_IDENTIFIER;
    }
    if (strcmp(value, "+") == 0 || strcmp(value, "-") == 0 || 
        strcmp(value, "*") == 0 || strcmp(value, "/") == 0 || 
        strcmp(value, "=") == 0 || strcmp(value, "==") == 0) {
        return TOKEN_OPERATOR;
    }
    return TOKEN_UNKNOWN;
}

void tokenize(const char* code) {
    char buffer[MAX_TOKEN_LENGTH];
    int index = 0;
    
    for (int i = 0; code[i] != '\0'; i++) {
        if (isspace(code[i]) || code[i] == ';' || code[i] == '{' || code[i] == '}') {
            if (index > 0) {
                buffer[index] = '\0';
                add_token(buffer, determine_type(buffer));
                index = 0;
            }
            if (code[i] != ' ') {
                buffer[0] = code[i];
                buffer[1] = '\0';
                add_token(buffer, TOKEN_SYMBOL);
            }
        } else {
            buffer[index++] = code[i];
        }
    }

    if (index > 0) {
        buffer[index] = '\0';
        add_token(buffer, determine_type(buffer));
    }
}

void print_tokens() {
    printf("Tokens:\n");
    for (int i = 0; i < token_count; i++) {
        printf("Value: %-15s Type: ", tokens[i].value);
        switch (tokens[i].type) {
            case TOKEN_KEYWORD: printf("Keyword\n"); break;
            case TOKEN_IDENTIFIER: printf("Identifier\n"); break;
            case TOKEN_CONSTANT: printf("Constant\n"); break;
            case TOKEN_OPERATOR: printf("Operator\n"); break;
            case TOKEN_SYMBOL: printf("Symbol\n"); break;
            default: printf("Unknown\n"); break;
        }
    }
}

int main() {
    const char* code = 
        "int main() {\n"
        "    int x = 10;\n"
        "    float y = 20.5;\n"
        "    if (x > y) {\n"
        "        return x;\n"
        "    } else {\n"
        "        return y;\n"
        "    }\n"
        "}\n";

    tokenize(code);
    print_tokens();
    
    return 0;
}