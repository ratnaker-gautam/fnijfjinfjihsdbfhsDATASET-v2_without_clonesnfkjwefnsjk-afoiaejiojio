//GPT-4o-mini DATASET v1.0 Category: Syntax parsing ; Style: accurate
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>

#define MAX_TOKEN_LENGTH 64
#define MAX_TOKENS 100

typedef enum {
    TOKEN_IDENTIFIER,
    TOKEN_NUMBER,
    TOKEN_OPERATOR,
    TOKEN_SEPARATOR,
    TOKEN_UNKNOWN,
    TOKEN_EOF
} TokenType;

typedef struct {
    TokenType type;
    char value[MAX_TOKEN_LENGTH];
} Token;

typedef struct {
    Token tokens[MAX_TOKENS];
    int current_token;
    int token_count;
} TokenList;

void init_token_list(TokenList *list) {
    list->current_token = 0;
    list->token_count = 0;
}

void add_token(TokenList *list, TokenType type, const char *value) {
    if (list->token_count < MAX_TOKENS) {
        list->tokens[list->token_count].type = type;
        strncpy(list->tokens[list->token_count].value, value, MAX_TOKEN_LENGTH);
        list->tokens[list->token_count].value[MAX_TOKEN_LENGTH - 1] = '\0'; // null-terminate
        list->token_count++;
    } else {
        fprintf(stderr, "Token list exceeds maximum limit.\n");
    }
}

char *evaluate_expression(const char *expression) {
    char *result = (char *)malloc(MAX_TOKEN_LENGTH);
    snprintf(result, MAX_TOKEN_LENGTH, "Result of '%s' evaluated.", expression);
    return result;
}

void tokenize(const char *source, TokenList *token_list) {
    const char *ptr = source;
    char buffer[MAX_TOKEN_LENGTH];
    int index = 0;

    while (*ptr) {
        if (isspace(*ptr)) {
            ptr++;
            continue;
        }

        if (isalpha(*ptr)) {
            index = 0;
            while (isalnum(*ptr) || *ptr == '_') {
                buffer[index++] = *ptr++;
            }
            buffer[index] = '\0';
            add_token(token_list, TOKEN_IDENTIFIER, buffer);
            continue;
        }

        if (isdigit(*ptr)) {
            index = 0;
            while (isdigit(*ptr)) {
                buffer[index++] = *ptr++;
            }
            buffer[index] = '\0';
            add_token(token_list, TOKEN_NUMBER, buffer);
            continue;
        }

        if (strchr("+-*/()", *ptr)) {
            buffer[0] = *ptr;
            buffer[1] = '\0';
            add_token(token_list, TOKEN_OPERATOR, buffer);
            ptr++;
            continue;
        }

        if (strchr(";,.{}", *ptr)) {
            buffer[0] = *ptr;
            buffer[1] = '\0';
            add_token(token_list, TOKEN_SEPARATOR, buffer);
            ptr++;
            continue;
        }

        buffer[0] = *ptr;
        buffer[1] = '\0';
        add_token(token_list, TOKEN_UNKNOWN, buffer);
        ptr++;
    }

    add_token(token_list, TOKEN_EOF, "EOF");
}

void print_tokens(TokenList *list) {
    for (int i = 0; i < list->token_count; i++) {
        printf("Token %d: Type = ", i);
        switch (list->tokens[i].type) {
            case TOKEN_IDENTIFIER:
                printf("IDENTIFIER, Value = '%s'\n", list->tokens[i].value);
                break;
            case TOKEN_NUMBER:
                printf("NUMBER, Value = '%s'\n", list->tokens[i].value);
                break;
            case TOKEN_OPERATOR:
                printf("OPERATOR, Value = '%s'\n", list->tokens[i].value);
                break;
            case TOKEN_SEPARATOR:
                printf("SEPARATOR, Value = '%s'\n", list->tokens[i].value);
                break;
            case TOKEN_UNKNOWN:
                printf("UNKNOWN, Value = '%s'\n", list->tokens[i].value);
                break;
            case TOKEN_EOF:
                printf("EOF\n");
                break;
        }
    }
}

int main() {
    const char *source_code = "int main() { int x = 10; float y = 20.5; x = x + (int)y; }";
    TokenList token_list;

    init_token_list(&token_list);
    tokenize(source_code, &token_list);
    print_tokens(&token_list);

    const char *expression = "x + y";
    char *result = evaluate_expression(expression);
    printf("%s\n", result);
    free(result);

    return 0;
}