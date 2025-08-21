//GPT-4o-mini DATASET v1.0 Category: Syntax parsing ; Style: unmistakable
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_LINE_LENGTH 1024
#define MAX_TOKENS 100
#define TOKEN_LENGTH 64

typedef enum {
    TOKEN_SPACE,
    TOKEN_IDENTIFIER,
    TOKEN_NUMBER,
    TOKEN_OPERATOR,
    TOKEN_PUNCTUATION,
    TOKEN_UNKNOWN
} TokenType;

typedef struct {
    char value[TOKEN_LENGTH];
    TokenType type;
} Token;

typedef struct {
    Token tokens[MAX_TOKENS];
    size_t count;
} TokenList;

void add_token(TokenList *list, const char *value, TokenType type) {
    if (list->count < MAX_TOKENS) {
        strncpy(list->tokens[list->count].value, value, TOKEN_LENGTH);
        list->tokens[list->count].type = type;
        list->count++;
    } else {
        printf("Token list is full!\n");
    }
}

void print_tokens(const TokenList *list) {
    for (size_t i = 0; i < list->count; i++) {
        const char *type_str;
        switch (list->tokens[i].type) {
            case TOKEN_SPACE: type_str = "SPACE"; break;
            case TOKEN_IDENTIFIER: type_str = "IDENTIFIER"; break;
            case TOKEN_NUMBER: type_str = "NUMBER"; break;
            case TOKEN_OPERATOR: type_str = "OPERATOR"; break;
            case TOKEN_PUNCTUATION: type_str = "PUNCTUATION"; break;
            default: type_str = "UNKNOWN"; break;
        }
        printf("Token: %-15s Type: %s\n", list->tokens[i].value, type_str);
    }
}

TokenType identify_token_type(const char c) {
    if (c == ' ' || c == '\t' || c == '\n') {
        return TOKEN_SPACE;
    } else if (c >= '0' && c <= '9') {
        return TOKEN_NUMBER;
    } else if ((c >= 'a' && c <= 'z') || (c >= 'A' && c <= 'Z') || c == '_') {
        return TOKEN_IDENTIFIER;
    } else if (strchr("+-*/%=<>!&|^", c) != NULL) {
        return TOKEN_OPERATOR;
    } else if (strchr("(){}[],;", c) != NULL) {
        return TOKEN_PUNCTUATION;
    }
    return TOKEN_UNKNOWN;
}

void parse_line(const char *line, TokenList *token_list) {
    size_t length = strlen(line);
    char current_token[TOKEN_LENGTH];
    size_t current_index = 0;

    for (size_t i = 0; i < length; i++) {
        TokenType type = identify_token_type(line[i]);

        if (type == TOKEN_SPACE) {
            if (current_index > 0) {
                current_token[current_index] = '\0';
                add_token(token_list, current_token, identify_token_type(current_token[0]));
                current_index = 0;
            }
        } else {
            current_token[current_index++] = line[i];
        }
    }

    // Add the last token if exists
    if (current_index > 0) {
        current_token[current_index] = '\0';
        add_token(token_list, current_token, identify_token_type(current_token[0]));
    }
}

int main() {
    char line[MAX_LINE_LENGTH];
    TokenList token_list;
    token_list.count = 0;

    printf("Enter a line of C code (type 'exit' to quit):\n");
    while (1) {
        // Get input from user
        fgets(line, MAX_LINE_LENGTH, stdin);
        
        // Check for exit command
        if (strncmp(line, "exit", 4) == 0) {
            break;
        }

        // Reset token list for a new line
        token_list.count = 0;

        // Parse the line
        parse_line(line, &token_list);
        
        // Print the tokens
        print_tokens(&token_list);
    }

    return 0;
}