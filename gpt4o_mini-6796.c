//GPT-4o-mini DATASET v1.0 Category: Syntax parsing ; Style: secure
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <stdbool.h>

#define MAX_TOKEN_LENGTH 100
#define MAX_NUM_TOKENS 100

typedef enum {
    TOKEN_IDENTIFIER,
    TOKEN_NUMBER,
    TOKEN_OPERATOR,
    TOKEN_KEYWORD,
    TOKEN_UNKNOWN
} TokenType;

typedef struct {
    TokenType type;
    char value[MAX_TOKEN_LENGTH];
} Token;

typedef struct {
    Token tokens[MAX_NUM_TOKENS];
    size_t token_count;
} TokenList;

const char *keywords[] = {"if", "else", "while", "return", "int", "float", NULL};

bool isKeyword(const char *word) {
    for (const char **kw = keywords; *kw; ++kw) {
        if (strcmp(word, *kw) == 0) {
            return true;
        }
    }
    return false;
}

TokenType identifyToken(const char *token) {
    if (isKeyword(token)) {
        return TOKEN_KEYWORD;
    }

    if (sscanf(token, "%d", NULL) == 1) {
        return TOKEN_NUMBER;
    }

    if (strchr("+-*/=()", token[0]) != NULL) {
        return TOKEN_OPERATOR;
    }

    if (isalpha(token[0]) || token[0] == '_') {
        return TOKEN_IDENTIFIER;
    }

    return TOKEN_UNKNOWN;
}

void tokenize(const char *input, TokenList *token_list) {
    char *input_copy = strdup(input);
    char *token = strtok(input_copy, " \n\t");
    
    while (token != NULL) {
        Token new_token;
        new_token.type = identifyToken(token); 
        strncpy(new_token.value, token, MAX_TOKEN_LENGTH);
        new_token.value[MAX_TOKEN_LENGTH - 1] = '\0'; // Ensure null-termination

        token_list->tokens[token_list->token_count++] = new_token;

        token = strtok(NULL, " \n\t");
    }
    
    free(input_copy);
}

void printTokenList(const TokenList *token_list) {
    for (size_t i = 0; i < token_list->token_count; i++) {
        const Token *token = &token_list->tokens[i];
        const char *type_str = "";

        switch (token->type) {
            case TOKEN_IDENTIFIER: type_str = "Identifier"; break;
            case TOKEN_NUMBER: type_str = "Number"; break;
            case TOKEN_OPERATOR: type_str = "Operator"; break;
            case TOKEN_KEYWORD: type_str = "Keyword"; break;
            case TOKEN_UNKNOWN: type_str = "Unknown"; break;
        }

        printf("Token[%zu]: Type: %s, Value: '%s'\n", i, type_str, token->value);
    }
}

void freeTokenList(TokenList *token_list) {
    // In this context, we don't have dynamically allocated fields to free.
    token_list->token_count = 0;
}

int main() {
    char input[256];
    TokenList token_list = { .token_count = 0 };

    printf("Enter C code to parse (type 'exit' to quit):\n");

    while (true) {
        printf("> ");
        if (!fgets(input, sizeof(input), stdin)) {
            break; // End on EOF or read error
        }

        if (strncmp(input, "exit", 4) == 0) {
            break;
        }

        tokenize(input, &token_list);
        printTokenList(&token_list);
        freeTokenList(&token_list);
    }

    return 0;
}