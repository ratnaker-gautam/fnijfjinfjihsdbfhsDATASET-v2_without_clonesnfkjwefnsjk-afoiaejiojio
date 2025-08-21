//GPT-4o-mini DATASET v1.0 Category: Syntax parsing ; Style: surprised
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_TOKENS 100
#define MAX_TOKEN_LENGTH 100

typedef enum {
    TOKEN_IDENTIFIER,
    TOKEN_NUMBER,
    TOKEN_OPERATOR,
    TOKEN_PUNCTUATION,
    TOKEN_KEYWORD,
    TOKEN_UNKNOWN
} TokenType;

typedef struct {
    char value[MAX_TOKEN_LENGTH];
    TokenType type;
} Token;

const char *keywords[] = {
    "int", "float", "return", "if", "else", "while", "for", "break", "continue", "void", NULL
};

int is_keyword(const char *value) {
    int i = 0;
    while (keywords[i]) {
        if (strcmp(keywords[i], value) == 0) {
            return 1;
        }
        i++;
    }
    return 0;
}

TokenType get_token_type(const char *value) {
    if (is_keyword(value)) {
        return TOKEN_KEYWORD;
    }
    if (isdigit(value[0])) {
        return TOKEN_NUMBER;
    }
    if (isalpha(value[0]) || value[0] == '_') {
        return TOKEN_IDENTIFIER;
    }
    if (strchr("+-*/=;", value[0])) {
        return TOKEN_OPERATOR;
    }
    return TOKEN_UNKNOWN;
}

void tokenize(const char *code, Token *tokens, int *token_count) {
    char *code_copy = strdup(code);
    char *token = strtok(code_copy, " \n\t;");
    while (token != NULL) {
        Token new_token;
        strcpy(new_token.value, token);
        new_token.type = get_token_type(token);
        tokens[(*token_count)++] = new_token;
        token = strtok(NULL, " \n\t;");
    }
    free(code_copy);
}

void print_tokens(const Token *tokens, int token_count) {
    for (int i = 0; i < token_count; i++) {
        printf("Token: %-10sType: ", tokens[i].value);
        switch (tokens[i].type) {
            case TOKEN_IDENTIFIER: printf("IDENTIFIER\n"); break;
            case TOKEN_NUMBER: printf("NUMBER\n"); break;
            case TOKEN_OPERATOR: printf("OPERATOR\n"); break;
            case TOKEN_PUNCTUATION: printf("PUNCTUATION\n"); break;
            case TOKEN_KEYWORD: printf("KEYWORD\n"); break;
            default: printf("UNKNOWN\n"); break;
        }
    }
}

int main() {
    char code[] =
        "int main() {\n"
        "    int a = 0;\n"
        "    float b = 3.14;\n"
        "    if (a < 10) {\n"
        "        a++;\n"
        "    }\n"
        "    return 0;\n"
        "}\n";

    Token tokens[MAX_TOKENS];
    int token_count = 0;

    printf("Surprise! Let's parse some C code!\n\n");
    tokenize(code, tokens, &token_count);
    
    printf("Here are the tokens found in the code:\n");
    print_tokens(tokens, token_count);

    printf("\nDone parsing! Enjoy your coding journey!\n");
    return 0;
}