//GPT-4o-mini DATASET v1.0 Category: Syntax parsing ; Style: artistic
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>

#define MAX_LENGTH 256
#define MAX_TOKENS 1024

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
    TokenType type;
    char value[MAX_LENGTH];
} Token;

void display_token(Token token) {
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
        case TOKEN_PUNCTUATION:
            printf("Punctuation: %s\n", token.value);
            break;
        case TOKEN_STRING:
            printf("String: %s\n", token.value);
            break;
        case TOKEN_UNKNOWN:
            printf("Unknown: %s\n", token.value);
            break;
    }
}

int is_keyword(const char* word) {
    const char* keywords[] = {"void", "int", "float", "double", "char", "if", "else", "for", "while", "return", "break", "continue", "switch", "case", "default", "include", "define", NULL};
    for (int i = 0; keywords[i] != NULL; i++) {
        if (strcmp(keywords[i], word) == 0) {
            return 1;
        }
    }
    return 0;
}

Token classify_token(const char* token_str) {
    Token token;
    strcpy(token.value, token_str);
    
    if (is_keyword(token_str)) {
        token.type = TOKEN_KEYWORD;
    } else if (isdigit(token_str[0])) {
        token.type = TOKEN_NUMBER;
    } else if (token_str[0] == '"' && token_str[strlen(token_str) - 1] == '"') {
        token.type = TOKEN_STRING;
    } else if (strchr("+-*/=;(){}", token_str[0])) {
        token.type = TOKEN_OPERATOR;
    } else if (isalpha(token_str[0]) || token_str[0] == '_') {
        token.type = TOKEN_IDENTIFIER;
    } else {
        token.type = TOKEN_UNKNOWN;
    }

    return token;
}

void tokenize(const char* code, Token tokens[], int* token_count) {
    char temp[MAX_LENGTH];
    int i = 0, j = 0;

    while (code[i] != '\0') {
        if (isspace(code[i])) {
            i++;
            continue;
        }

        if (isalpha(code[i]) || code[i] == '_') {
            j = 0;
            while (isalnum(code[i]) || code[i] == '_') {
                temp[j++] = code[i++];
            }
            temp[j] = '\0';
            tokens[(*token_count)++] = classify_token(temp);
        } else if (isdigit(code[i])) {
            j = 0;
            while (isdigit(code[i])) {
                temp[j++] = code[i++];
            }
            temp[j] = '\0';
            tokens[(*token_count)++] = classify_token(temp);
        } else if (code[i] == '"' || (code[i] == '\'' && code[i + 1] == '\'')) {
            j = 0;
            while (code[i] != '"' && code[i] != '\0') {
                temp[j++] = code[i++];
            }
            temp[j++] = '"';
            temp[j] = '\0';
            if (code[i] == '"') { 
                tokens[(*token_count)++] = classify_token(temp);
            }
            i++;
        } else {
            temp[0] = code[i];
            temp[1] = '\0';
            tokens[(*token_count)++] = classify_token(temp);
            i++;
        }
    }
}

int main() {
    const char* code = "int main() {\n"
                      "    float x = 5.0;\n"
                      "    if (x > 0) {\n"
                      "        printf(\"Positive number\\n\");\n"
                      "    } else {\n"
                      "        printf(\"Non-positive number\\n\");\n"
                      "    }\n"
                      "    return 0;\n"
                      "}\n";
    
    Token tokens[MAX_TOKENS];
    int token_count = 0;

    tokenize(code, tokens, &token_count);

    printf("Tokens:\n");
    for (int i = 0; i < token_count; i++) {
        display_token(tokens[i]);
    }

    return 0;
}