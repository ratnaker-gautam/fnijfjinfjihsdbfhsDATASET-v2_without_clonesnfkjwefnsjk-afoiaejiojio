//GPT-4o-mini DATASET v1.0 Category: Syntax parsing ; Style: automated
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>

#define MAX_TOKEN_SIZE 100
#define MAX_LINE_LENGTH 1024

typedef enum {
    TOKEN_TYPE_IDENTIFIER,
    TOKEN_TYPE_NUMBER,
    TOKEN_TYPE_OPERATOR,
    TOKEN_TYPE_KEYWORD,
    TOKEN_TYPE_PUNCTUATION,
    TOKEN_TYPE_UNKNOWN
} TokenType;

typedef struct {
    char value[MAX_TOKEN_SIZE];
    TokenType type;
} Token;

const char *keywords[] = {
    "int", "float", "double", "return", "if", "else", "while", "for", NULL
};

const char *operators[] = {
    "+", "-", "*", "/", "=", "==", ">", "<", "!=", NULL
};

int is_keyword(const char *token) {
    for (int i = 0; keywords[i] != NULL; i++) {
        if (strcmp(token, keywords[i]) == 0) {
            return 1;
        }
    }
    return 0;
}

int is_operator(const char *token) {
    for (int i = 0; operators[i] != NULL; i++) {
        if (strcmp(token, operators[i]) == 0) {
            return 1;
        }
    }
    return 0;
}

TokenType identify_token(const char *token) {
    if (isdigit(token[0])) {
        return TOKEN_TYPE_NUMBER;
    }
    if (isalpha(token[0]) || token[0] == '_') {
        return is_keyword(token) ? TOKEN_TYPE_KEYWORD : TOKEN_TYPE_IDENTIFIER;
    }
    if (is_operator(token)) {
        return TOKEN_TYPE_OPERATOR;
    }
    if (strchr("(){}[];,", token[0]) != NULL) {
        return TOKEN_TYPE_PUNCTUATION;
    }
    return TOKEN_TYPE_UNKNOWN;
}

void tokenize_line(const char *line) {
    char *line_copy = strdup(line);
    char *token = strtok(line_copy, " \t\n");
    while (token != NULL) {
        Token current_token;
        strcpy(current_token.value, token);
        current_token.type = identify_token(token);

        switch (current_token.type) {
            case TOKEN_TYPE_IDENTIFIER:
                printf("Identifier: %s\n", current_token.value);
                break;
            case TOKEN_TYPE_NUMBER:
                printf("Number: %s\n", current_token.value);
                break;
            case TOKEN_TYPE_OPERATOR:
                printf("Operator: %s\n", current_token.value);
                break;
            case TOKEN_TYPE_KEYWORD:
                printf("Keyword: %s\n", current_token.value);
                break;
            case TOKEN_TYPE_PUNCTUATION:
                printf("Punctuation: %s\n", current_token.value);
                break;
            default:
                printf("Unknown token: %s\n", current_token.value);
        }
        token = strtok(NULL, " \t\n");
    }
    free(line_copy);
}

void parse_code(const char *code) {
    char *line = strtok(code, "\n");
    while (line != NULL) {
        tokenize_line(line);
        line = strtok(NULL, "\n");
    }
}

int main() {
    const char *sample_code =
        "int main() {\n"
        "    int a = 5;\n"
        "    float b = 3.14;\n"
        "    if (a > b) {\n"
        "        return a;\n"
        "    } else {\n"
        "        return -1;\n"
        "    }\n"
        "}\n";

    printf("Parsing code:\n%s\n", sample_code);
    parse_code(sample_code);
    
    return 0;
}