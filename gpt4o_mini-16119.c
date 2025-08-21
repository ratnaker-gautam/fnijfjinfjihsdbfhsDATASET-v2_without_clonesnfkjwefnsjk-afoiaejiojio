//GPT-4o-mini DATASET v1.0 Category: Syntax parsing ; Style: ultraprecise
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>

#define MAX_TOKEN_LENGTH 64
#define MAX_NUM_TOKENS 128

typedef enum {
    TOKEN_UNKNOWN,
    TOKEN_IDENTIFIER,
    TOKEN_NUMBER,
    TOKEN_OPERATOR,
    TOKEN_KEYWORD,
    TOKEN_PUNCTUATOR
} TokenType;

typedef struct {
    TokenType type;
    char value[MAX_TOKEN_LENGTH];
} Token;

const char *keywords[] = {"int", "float", "return", "if", "else", "while", "for", NULL};

int is_keyword(const char *word) {
    for (int i = 0; keywords[i] != NULL; i++) {
        if (strcmp(word, keywords[i]) == 0) {
            return 1;
        }
    }
    return 0;
}

TokenType classify_token(const char *token) {
    if (isdigit(token[0])) {
        return TOKEN_NUMBER;
    }
    if (isalpha(token[0])) {
        return (is_keyword(token)) ? TOKEN_KEYWORD : TOKEN_IDENTIFIER;
    }
    if (strchr("+-*/=<>!;", token[0]) != NULL) {
        return TOKEN_OPERATOR;
    }
    if (strchr("()[]{}", token[0]) != NULL) {
        return TOKEN_PUNCTUATOR;
    }
    return TOKEN_UNKNOWN;
}

void tokenize(const char *source_code, Token tokens[MAX_NUM_TOKENS], int *token_count) {
    const char *current = source_code;
    char current_token[MAX_TOKEN_LENGTH];
    int index = 0;

    while (*current != '\0') {
        if (isspace(*current)) {
            current++;
            continue;
        }

        if (isalpha(*current) || isdigit(*current)) {
            index = 0;
            while (isalnum(*current) || *current == '_') {
                current_token[index++] = *current++;
            }
            current_token[index] = '\0';

            tokens[*token_count].type = classify_token(current_token);
            strcpy(tokens[*token_count].value, current_token);
            (*token_count)++;
            continue;
        }

        if (strchr("+-*/=<>!;", *current) != NULL) {
            current_token[0] = *current;
            current_token[1] = '\0';

            tokens[*token_count].type = classify_token(current_token);
            strcpy(tokens[*token_count].value, current_token);
            (*token_count)++;
            current++;
            continue;
        }

        if (strchr("()[]{}", *current) != NULL) {
            current_token[0] = *current;
            current_token[1] = '\0';

            tokens[*token_count].type = TOKEN_PUNCTUATOR;
            strcpy(tokens[*token_count].value, current_token);
            (*token_count)++;
            current++;
            continue;
        }

        current++;
    }
}

void print_tokens(Token tokens[MAX_NUM_TOKENS], int token_count) {
    printf("Tokens:\n");
    for (int i = 0; i < token_count; i++) {
        switch (tokens[i].type) {
            case TOKEN_NUMBER:
                printf("NUMBER: %s\n", tokens[i].value);
                break;
            case TOKEN_IDENTIFIER:
                printf("IDENTIFIER: %s\n", tokens[i].value);
                break;
            case TOKEN_KEYWORD:
                printf("KEYWORD: %s\n", tokens[i].value);
                break;
            case TOKEN_OPERATOR:
                printf("OPERATOR: %s\n", tokens[i].value);
                break;
            case TOKEN_PUNCTUATOR:
                printf("PUNCTUATOR: %s\n", tokens[i].value);
                break;
            default:
                printf("UNKNOWN: %s\n", tokens[i].value);
                break;
        }
    }
}

int main() {
    const char *source_code = "int main() {\n"
                              "    int a = 5;\n"
                              "    float b = 3.14;\n"
                              "    if (a > b) {\n"
                              "        return a;\n"
                              "    } else {\n"
                              "        return b;\n"
                              "    }\n"
                              "}\n";
    
    Token tokens[MAX_NUM_TOKENS];
    int token_count = 0;

    tokenize(source_code, tokens, &token_count);
    print_tokens(tokens, token_count);

    return 0;
}