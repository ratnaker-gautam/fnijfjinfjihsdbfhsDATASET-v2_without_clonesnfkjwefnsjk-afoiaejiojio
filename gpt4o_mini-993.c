//GPT-4o-mini DATASET v1.0 Category: Syntax parsing ; Style: rigorous
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>

#define MAX_LINE_LENGTH 256
#define MAX_TOKEN_LENGTH 64
#define MAX_NUM_TOKENS 100

typedef enum {
    TOKEN_TYPE_UNKNOWN,
    TOKEN_TYPE_KEYWORD,
    TOKEN_TYPE_IDENTIFIER,
    TOKEN_TYPE_NUMBER,
    TOKEN_TYPE_STRING,
    TOKEN_TYPE_OPERATOR,
    TOKEN_TYPE_PUNCTUATION,
} TokenType;

typedef struct {
    char token[MAX_TOKEN_LENGTH];
    TokenType type;
} Token;

const char *keywords[] = {
    "int", "float", "double", "char", "void", "if", "else", "while", "for", "return", NULL
};

const char operators[] = "+-*/%=&|!<>^";
const char punctuation[] = ",;(){}[]";

int is_keyword(const char *word) {
    for (int i = 0; keywords[i] != NULL; i++) {
        if (strcmp(word, keywords[i]) == 0) {
            return 1;
        }
    }
    return 0;
}

int is_operator(char c) {
    return strchr(operators, c) != NULL;
}

int is_punctuation(char c) {
    return strchr(punctuation, c) != NULL;
}

int is_whitespace(char c) {
    return isspace(c) || c == '\0';
}

void tokenize_line(char *line, Token *tokens, int *token_count) {
    char current_token[MAX_TOKEN_LENGTH];
    int token_index = 0;
    int line_length = strlen(line);

    for (int i = 0; i < line_length; i++) {
        char c = line[i];

        if (is_whitespace(c)) {
            if (token_index > 0) {
                current_token[token_index] = '\0';
                if (isdigit(current_token[0])) {
                    tokens[*token_count].type = TOKEN_TYPE_NUMBER;
                } else if (is_keyword(current_token)) {
                    tokens[*token_count].type = TOKEN_TYPE_KEYWORD;
                } else {
                    tokens[*token_count].type = TOKEN_TYPE_IDENTIFIER;
                }
                strcpy(tokens[*token_count].token, current_token);
                (*token_count)++;
                token_index = 0;
            }
        } else if (is_operator(c)) {
            if (token_index > 0) {
                current_token[token_index] = '\0';
                tokens[*token_count].type = TOKEN_TYPE_IDENTIFIER;
                strcpy(tokens[*token_count].token, current_token);
                (*token_count)++;
                token_index = 0;
            }
            current_token[0] = c;
            current_token[1] = '\0';
            tokens[*token_count].type = TOKEN_TYPE_OPERATOR;
            strcpy(tokens[*token_count].token, current_token);
            (*token_count)++;
        } else if (is_punctuation(c)) {
            if (token_index > 0) {
                current_token[token_index] = '\0';
                tokens[*token_count].type = TOKEN_TYPE_IDENTIFIER;
                strcpy(tokens[*token_count].token, current_token);
                (*token_count)++;
                token_index = 0;
            }
            current_token[0] = c;
            current_token[1] = '\0';
            tokens[*token_count].type = TOKEN_TYPE_PUNCTUATION;
            strcpy(tokens[*token_count].token, current_token);
            (*token_count)++;
        } else {
            current_token[token_index++] = c;
        }
    }

    if (token_index > 0) {
        current_token[token_index] = '\0';
        if (isdigit(current_token[0])) {
            tokens[*token_count].type = TOKEN_TYPE_NUMBER;
        } else if (is_keyword(current_token)) {
            tokens[*token_count].type = TOKEN_TYPE_KEYWORD;
        } else {
            tokens[*token_count].type = TOKEN_TYPE_IDENTIFIER;
        }
        strcpy(tokens[*token_count].token, current_token);
        (*token_count)++;
    }
}

void print_tokens(Token *tokens, int token_count) {
    printf("Tokens:\n");
    for (int i = 0; i < token_count; i++) {
        printf("Token: '%s', Type: ", tokens[i].token);
        switch (tokens[i].type) {
            case TOKEN_TYPE_KEYWORD:
                printf("Keyword");
                break;
            case TOKEN_TYPE_IDENTIFIER:
                printf("Identifier");
                break;
            case TOKEN_TYPE_NUMBER:
                printf("Number");
                break;
            case TOKEN_TYPE_OPERATOR:
                printf("Operator");
                break;
            case TOKEN_TYPE_PUNCTUATION:
                printf("Punctuation");
                break;
            default:
                printf("Unknown");
                break;
        }
        printf("\n");
    }
}

int main() {
    char line[MAX_LINE_LENGTH];
    Token tokens[MAX_NUM_TOKENS];
    int token_count;

    printf("Enter C code (type 'exit' to quit):\n");
    while (1) {
        printf("> ");
        fgets(line, sizeof(line), stdin);
        if (strcmp(line, "exit\n") == 0) {
            break;
        }

        token_count = 0;
        tokenize_line(line, tokens, &token_count);
        print_tokens(tokens, token_count);
    }

    return 0;
}