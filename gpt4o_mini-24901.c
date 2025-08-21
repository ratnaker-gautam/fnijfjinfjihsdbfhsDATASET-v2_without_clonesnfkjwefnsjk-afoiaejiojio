//GPT-4o-mini DATASET v1.0 Category: Syntax parsing ; Style: mind-bending
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_LENGTH 256
#define TOKEN_SIZE 128

typedef enum {
    TOKEN_TYPE_UNKNOWN,
    TOKEN_TYPE_KEYWORD,
    TOKEN_TYPE_IDENTIFIER,
    TOKEN_TYPE_NUMBER,
    TOKEN_TYPE_OPERATOR,
    TOKEN_TYPE_STRING,
    TOKEN_TYPE_PUNCTUATION
} TokenType;

typedef struct {
    TokenType type;
    char value[TOKEN_SIZE];
} Token;

const char *keywords[] = {
    "int", "return", "void", "if", "else", "while", "for", "break", "continue", "switch", "case", "default", "char", "float"
};

int is_keyword(const char *str) {
    for (size_t i = 0; i < sizeof(keywords) / sizeof(keywords[0]); ++i) {
        if (strcmp(str, keywords[i]) == 0) {
            return 1;
        }
    }
    return 0;
}

int is_identifier(const char *str) {
    return str[0] >= 'a' && str[0] <= 'z' || 
           str[0] >= 'A' && str[0] <= 'Z' || 
           str[0] == '_';
}

int is_number(const char *str) {
    for (size_t i = 0; str[i] != '\0'; ++i) {
        if (str[i] < '0' || str[i] > '9') return 0;
    }
    return 1;
}

int is_operator(const char c) {
    return c == '+' || c == '-' || c == '*' || c == '/' || 
           c == '=' || c == '>' || c == '<' || c == '!' || 
           c == '&' || c == '|' || c == '%';
}

int is_punctuation(const char c) {
    return c == ';' || c == ',' || c == '{' || c == '}' || 
           c == '(' || c == ')' || c == '[' || c == ']';
}

void print_token(const Token token) {
    const char *type_str[] = {"Unknown", "Keyword", "Identifier", "Number", "Operator", "String", "Punctuation"};
    printf("Token: %-20s Type: %s\n", token.value, type_str[token.type]);
}

void tokenize(const char *input) {
    char buffer[MAX_LENGTH];
    size_t buffer_index = 0;
    
    for (size_t i = 0; input[i] != '\0'; ++i) {
        char current = input[i];
        
        if (current == ' ' || current == '\n' || current == '\t') {
            if (buffer_index > 0) {
                buffer[buffer_index] = '\0';
                Token token;

                if (is_keyword(buffer)) {
                    token.type = TOKEN_TYPE_KEYWORD;
                } else if (is_identifier(buffer)) {
                    token.type = TOKEN_TYPE_IDENTIFIER;
                } else if (is_number(buffer)) {
                    token.type = TOKEN_TYPE_NUMBER;
                } else {
                    token.type = TOKEN_TYPE_UNKNOWN;
                }
                strcpy(token.value, buffer);
                print_token(token);
                buffer_index = 0;
            }
            continue;
        }

        if (is_operator(current) || is_punctuation(current)) {
            if (buffer_index > 0) {
                buffer[buffer_index] = '\0';
                Token token;

                if (is_keyword(buffer)) {
                    token.type = TOKEN_TYPE_KEYWORD;
                } else if (is_identifier(buffer)) {
                    token.type = TOKEN_TYPE_IDENTIFIER;
                } else if (is_number(buffer)) {
                    token.type = TOKEN_TYPE_NUMBER;
                } else {
                    token.type = TOKEN_TYPE_UNKNOWN;
                }
                strcpy(token.value, buffer);
                print_token(token);
                buffer_index = 0;
            }

            Token token;
            token.type = is_operator(current) ? TOKEN_TYPE_OPERATOR : TOKEN_TYPE_PUNCTUATION;
            snprintf(token.value, TOKEN_SIZE, "%c", current);
            print_token(token);
            continue;
        }

        buffer[buffer_index++] = current;
    }
    
    if (buffer_index > 0) {
        buffer[buffer_index] = '\0';
        Token token;

        if (is_keyword(buffer)) {
            token.type = TOKEN_TYPE_KEYWORD;
        } else if (is_identifier(buffer)) {
            token.type = TOKEN_TYPE_IDENTIFIER;
        } else if (is_number(buffer)) {
            token.type = TOKEN_TYPE_NUMBER;
        } else {
            token.type = TOKEN_TYPE_UNKNOWN;
        }
        strcpy(token.value, buffer);
        print_token(token);
    }
}

int main() {
    const char *code_snippet = "int main() {\n"
                               "    if (a > 10) {\n"
                               "        return 1;\n"
                               "    }\n"
                               "    return 0;\n"
                               "}\n";
    printf("Tokenizing code snippet:\n%s\n", code_snippet);
    tokenize(code_snippet);
    return 0;
}