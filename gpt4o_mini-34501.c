//GPT-4o-mini DATASET v1.0 Category: Syntax parsing ; Style: dynamic
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>

#define MAX_LINE_LENGTH 256
#define MAX_TOKEN_LENGTH 64
#define MAX_NUM_TOKENS 128

typedef enum {
    TOKEN_IDENTIFIER,
    TOKEN_NUMBER,
    TOKEN_OPERATOR,
    TOKEN_KEYWORD,
    TOKEN_DELIMITER,
    TOKEN_UNKNOWN,
} TokenType;

typedef struct {
    char token[MAX_TOKEN_LENGTH];
    TokenType type;
} Token;

typedef struct {
    Token tokens[MAX_NUM_TOKENS];
    int count;
} TokenList;

const char *keywords[] = {
    "int", "float", "double", "char", "void",
    "if", "else", "while", "for", "return", 
    "break", "continue", "switch", "case", "default",
    "struct", "union", "typedef"
};

int is_keyword(const char *token) {
    for (size_t i = 0; i < sizeof(keywords) / sizeof(char *); i++) {
        if (strcmp(token, keywords[i]) == 0) {
            return 1;
        }
    }
    return 0;
}

int is_operator(char c) {
    return strchr("+-*/%=&|<>!?", c) != NULL;
}

int is_delimiter(char c) {
    return strchr("(){}[],;:", c) != NULL;
}

void tokenize_line(const char *line, TokenList *token_list) {
    int i = 0, j = 0, len = strlen(line);
    char current_token[MAX_TOKEN_LENGTH];
    memset(current_token, 0, sizeof(current_token));

    while (i < len) {
        if (isspace(line[i])) {
            i++;
            continue;
        }

        // Identifiers and keywords
        if (isalpha(line[i]) || line[i] == '_') {
            j = 0;
            while (isalnum(line[i]) || line[i] == '_') {
                current_token[j++] = line[i++];
            }
            current_token[j] = '\0';
            TokenType type = is_keyword(current_token) ? TOKEN_KEYWORD : TOKEN_IDENTIFIER;
            strcpy(token_list->tokens[token_list->count].token, current_token);
            token_list->tokens[token_list->count].type = type;
            token_list->count++;
            memset(current_token, 0, sizeof(current_token));
            continue;
        }

        // Numbers
        if (isdigit(line[i])) {
            j = 0;
            while (isdigit(line[i])) {
                current_token[j++] = line[i++];
            }
            current_token[j] = '\0';
            strcpy(token_list->tokens[token_list->count].token, current_token);
            token_list->tokens[token_list->count].type = TOKEN_NUMBER;
            token_list->count++;
            memset(current_token, 0, sizeof(current_token));
            continue;
        }

        // Operators
        if (is_operator(line[i])) {
            current_token[0] = line[i++];
            current_token[1] = '\0';
            strcpy(token_list->tokens[token_list->count].token, current_token);
            token_list->tokens[token_list->count].type = TOKEN_OPERATOR;
            token_list->count++;
            memset(current_token, 0, sizeof(current_token));
            continue;
        }

        // Delimiters
        if (is_delimiter(line[i])) {
            current_token[0] = line[i++];
            current_token[1] = '\0';
            strcpy(token_list->tokens[token_list->count].token, current_token);
            token_list->tokens[token_list->count].type = TOKEN_DELIMITER;
            token_list->count++;
            memset(current_token, 0, sizeof(current_token));
            continue;
        }

        // Unknown
        current_token[0] = line[i++];
        current_token[1] = '\0';
        strcpy(token_list->tokens[token_list->count].token, current_token);
        token_list->tokens[token_list->count].type = TOKEN_UNKNOWN;
        token_list->count++;
        memset(current_token, 0, sizeof(current_token));
    }
}

void print_tokens(TokenList *token_list) {
    printf("Tokens:\n");
    for (int i = 0; i < token_list->count; i++) {
        printf("Token: %s, Type: %d\n", token_list->tokens[i].token, token_list->tokens[i].type);
    }
}

void parse_code(const char *filename) {
    FILE *file = fopen(filename, "r");
    char line[MAX_LINE_LENGTH];
    TokenList token_list;
    token_list.count = 0;

    if (!file) {
        fprintf(stderr, "Error opening file: %s\n", filename);
        return;
    }

    while (fgets(line, sizeof(line), file)) {
        tokenize_line(line, &token_list);
    }
    
    fclose(file);
    print_tokens(&token_list);
}

int main(int argc, char *argv[]) {
    if (argc != 2) {
        printf("Usage: %s <filename>\n", argv[0]);
        return EXIT_FAILURE;
    }

    parse_code(argv[1]);
    return EXIT_SUCCESS;
}