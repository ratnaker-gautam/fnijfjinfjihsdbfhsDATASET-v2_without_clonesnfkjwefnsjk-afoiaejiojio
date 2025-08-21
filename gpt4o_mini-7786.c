//GPT-4o-mini DATASET v1.0 Category: Syntax parsing ; Style: sophisticated
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>

#define MAX_TOKENS 100
#define MAX_TOKEN_LENGTH 100

typedef enum {
    TOKEN_KEYWORD,
    TOKEN_IDENTIFIER,
    TOKEN_CONSTANT,
    TOKEN_STRING,
    TOKEN_OPERATOR,
    TOKEN_PUNCTUATION,
    TOKEN_UNKNOWN
} TokenType;

typedef struct {
    char value[MAX_TOKEN_LENGTH];
    TokenType type;
} Token;

const char *keywords[] = {
    "int", "float", "double", "char", "void", "if", "else", "for", "while", "return", "break", "continue", 
    "switch", "case", "default", "typedef", "struct", "union", "enum", "goto", "sizeof", NULL
};

int is_keyword(const char *token) {
    for (int i = 0; keywords[i] != NULL; i++) {
        if (strcmp(token, keywords[i]) == 0) {
            return 1;
        }
    }
    return 0;
}

TokenType get_token_type(const char *token) {
    if (is_keyword(token)) {
        return TOKEN_KEYWORD;
    } 
    if (isdigit(token[0])) {
        return TOKEN_CONSTANT;
    } 
    if (token[0] == '"' && token[strlen(token) - 1] == '"') {
        return TOKEN_STRING;
    }
    if (isalpha(token[0]) || token[0] == '_') {
        return TOKEN_IDENTIFIER;
    }
    if (strchr("+-*/=<>!&|^%?", token[0]) != NULL) {
        return TOKEN_OPERATOR;
    }
    if (strchr("();,{}[]", token[0]) != NULL) {
        return TOKEN_PUNCTUATION;
    }
    return TOKEN_UNKNOWN;
}

void tokenize(const char *source, Token *tokens, int *token_count) {
    char *buffer = (char *)malloc(strlen(source) + 1);
    strcpy(buffer, source);
    
    char *pch = strtok(buffer, " \t\n");
    while (pch != NULL) {
        Token new_token;
        strcpy(new_token.value, pch);
        new_token.type = get_token_type(pch);
        tokens[(*token_count)++] = new_token;

        pch = strtok(NULL, " \t\n");
    }
    
    free(buffer);
}

void print_tokens(Token *tokens, int token_count) {
    printf("Tokens:\n");
    for (int i = 0; i < token_count; i++) {
        printf("Value: %-12s Type: ", tokens[i].value);
        switch (tokens[i].type) {
            case TOKEN_KEYWORD:      printf("KEYWORD\n"); break;
            case TOKEN_IDENTIFIER:   printf("IDENTIFIER\n"); break;
            case TOKEN_CONSTANT:     printf("CONSTANT\n"); break;
            case TOKEN_STRING:       printf("STRING\n"); break;
            case TOKEN_OPERATOR:     printf("OPERATOR\n"); break;
            case TOKEN_PUNCTUATION:  printf("PUNCTUATION\n"); break;
            default:                printf("UNKNOWN\n"); break;
        }
    }
}

int main() {
    char source_code[] = 
        "int main() {\n"
        "    int a = 5;\n"
        "    float b = 3.14;\n"
        "    char str[] = \"Hello World\";\n"
        "    if (a > 0) {\n"
        "        b += a;\n"
        "    }\n"
        "    return 0;\n"
        "}\n";
    
    Token tokens[MAX_TOKENS];
    int token_count = 0;

    tokenize(source_code, tokens, &token_count);
    print_tokens(tokens, token_count);
    
    return 0;
}