//GPT-4o-mini DATASET v1.0 Category: Syntax parsing ; Style: dynamic
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>

#define MAX_TOKEN_LENGTH 50
#define MAX_NUM_TOKENS 100
#define MAX_INPUT_LENGTH 256

typedef enum {
    TOKEN_TYPE_KEYWORD,
    TOKEN_TYPE_IDENTIFIER,
    TOKEN_TYPE_LITERAL,
    TOKEN_TYPE_OPERATOR,
    TOKEN_TYPE_DELIMITER,
    TOKEN_TYPE_UNKNOWN
} TokenType;

typedef struct {
    char value[MAX_TOKEN_LENGTH];
    TokenType type;
} Token;

const char *keywords[] = {
    "int", "float", "double", "char", "if", "else", "while", "return", "void", "for"
};
const int num_keywords = sizeof(keywords) / sizeof(keywords[0]);

int is_keyword(const char *token) {
    for (int i = 0; i < num_keywords; i++) {
        if (strcmp(token, keywords[i]) == 0) {
            return 1;
        }
    }
    return 0;
}

int is_operator(char c) {
    return c == '+' || c == '-' || c == '*' || c == '/' || c == '=' || c == '<' || c == '>';
}

int is_delimiter(char c) {
    return c == ';' || c == ',' || c == '(' || c == ')' || c == '{' || c == '}';
}

TokenType classify_token(const char *token) {
    if (is_keyword(token)) {
        return TOKEN_TYPE_KEYWORD;
    } else if (isdigit(token[0]) || (token[0] == '-' && isdigit(token[1]))) {
        return TOKEN_TYPE_LITERAL;
    } else if (is_operator(token[0]) && strlen(token) == 1) {
        return TOKEN_TYPE_OPERATOR;
    } else if (is_delimiter(token[0]) && strlen(token) == 1) {
        return TOKEN_TYPE_DELIMITER;
    } else {
        return TOKEN_TYPE_IDENTIFIER;
    }
}

void tokenize(const char *input, Token *tokens, int *token_count) {
    char buffer[MAX_TOKEN_LENGTH];
    int buf_index = 0;

    for (int i = 0; input[i] != '\0'; i++) {
        char current = input[i];

        if (isspace(current)) {
            if (buf_index > 0) {
                buffer[buf_index] = '\0';
                strcpy(tokens[*token_count].value, buffer);
                tokens[*token_count].type = classify_token(buffer);
                (*token_count)++;
                buf_index = 0;
            }
        } else if (is_operator(current) || is_delimiter(current)) {
            if (buf_index > 0) {
                buffer[buf_index] = '\0';
                strcpy(tokens[*token_count].value, buffer);
                tokens[*token_count].type = classify_token(buffer);
                (*token_count)++;
                buf_index = 0;
            }

            buffer[0] = current;
            buffer[1] = '\0';
            strcpy(tokens[*token_count].value, buffer);
            tokens[*token_count].type = classify_token(buffer);
            (*token_count)++;
        } else {
            buffer[buf_index++] = current;
        }
    }

    if (buf_index > 0) {
        buffer[buf_index] = '\0';
        strcpy(tokens[*token_count].value, buffer);
        tokens[*token_count].type = classify_token(buffer);
        (*token_count)++;
    }
}

void print_tokens(Token *tokens, int token_count) {
    printf("Tokens:\n");
    for (int i = 0; i < token_count; i++) {
        printf("Value: '%s', Type: ", tokens[i].value);
        switch (tokens[i].type) {
            case TOKEN_TYPE_KEYWORD:
                printf("Keyword\n");
                break;
            case TOKEN_TYPE_IDENTIFIER:
                printf("Identifier\n");
                break;
            case TOKEN_TYPE_LITERAL:
                printf("Literal\n");
                break;
            case TOKEN_TYPE_OPERATOR:
                printf("Operator\n");
                break;
            case TOKEN_TYPE_DELIMITER:
                printf("Delimiter\n");
                break;
            default:
                printf("Unknown\n");
        }
    }
}

int main() {
    char input[MAX_INPUT_LENGTH];
    Token tokens[MAX_NUM_TOKENS];
    int token_count = 0;

    printf("Enter C code to parse (max %d characters):\n", MAX_INPUT_LENGTH);
    fgets(input, MAX_INPUT_LENGTH, stdin);
    input[strcspn(input, "\n")] = 0; // Remove trailing newline

    tokenize(input, tokens, &token_count);
    print_tokens(tokens, token_count);

    return 0;
}