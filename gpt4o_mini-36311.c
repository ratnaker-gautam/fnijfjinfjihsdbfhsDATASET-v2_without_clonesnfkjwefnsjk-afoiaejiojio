//GPT-4o-mini DATASET v1.0 Category: Syntax parsing ; Style: puzzling
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_LINE_LENGTH 256
#define MAX_TOKEN_LENGTH 64
#define MAX_SYMBOLS 128

typedef enum { 
    TOKEN_KEYWORD, TOKEN_IDENTIFIER, TOKEN_NUMBER, TOKEN_OPERATOR, TOKEN_SEMICOLON, TOKEN_UNKNOWN 
} TokenType;

typedef struct {
    char name[MAX_TOKEN_LENGTH];
    TokenType type;
} Token;

typedef struct {
    Token tokens[MAX_LINE_LENGTH];
    int count;
} TokenList;

void tokenize_line(const char *line, TokenList *token_list);
void print_tokens(const TokenList *token_list);
int is_keyword(const char *word);
int is_number(const char *word);
int is_operator(const char *ch);

const char *keywords[] = {
    "int", "float", "char", "return", "if", "else", "while", "for", "void", "break", "continue", "sizeof"
};

int main() {
    char line[MAX_LINE_LENGTH];
    TokenList token_list;

    printf("Enter your C code (type 'exit' to quit):\n");
    while (1) {
        printf("> ");
        if (fgets(line, sizeof(line), stdin) == NULL || strcmp(line, "exit\n") == 0) {
            break;
        }
        // Remove newline character
        line[strcspn(line, "\n")] = 0;

        // Tokenize line
        token_list.count = 0;
        tokenize_line(line, &token_list);

        // Print tokens
        print_tokens(&token_list);
    }
    return 0;
}

void tokenize_line(const char *line, TokenList *token_list) {
    const char *ptr = line;
    char current_token[MAX_TOKEN_LENGTH];
    int index = 0;

    while (*ptr) {
        // Skip whitespace
        if (*ptr == ' ' || *ptr == '\t') {
            ptr++;
            continue;
        }

        // Handle semicolon
        if (*ptr == ';') {
            strcpy(token_list->tokens[token_list->count].name, ";");
            token_list->tokens[token_list->count].type = TOKEN_SEMICOLON;
            token_list->count++;
            ptr++;
            continue;
        }

        // Handle identifiers and keywords
        if (isalpha(*ptr) || *ptr == '_') {
            while (isalnum(*ptr) || *ptr == '_') {
                current_token[index++] = *ptr++;
            }
            current_token[index] = '\0';
            TokenType type = is_keyword(current_token) ? TOKEN_KEYWORD : TOKEN_IDENTIFIER;
            strcpy(token_list->tokens[token_list->count].name, current_token);
            token_list->tokens[token_list->count].type = type;
            token_list->count++;
            index = 0;
            continue;
        }

        // Handle numbers
        if (isdigit(*ptr)) {
            while (isdigit(*ptr)) {
                current_token[index++] = *ptr++;
            }
            current_token[index] = '\0';
            strcpy(token_list->tokens[token_list->count].name, current_token);
            token_list->tokens[token_list->count].type = TOKEN_NUMBER;
            token_list->count++;
            index = 0;
            continue;
        }

        // Handle operators
        if (is_operator(ptr)) {
            current_token[0] = *ptr++;
            current_token[1] = '\0';
            strcpy(token_list->tokens[token_list->count].name, current_token);
            token_list->tokens[token_list->count].type = TOKEN_OPERATOR;
            token_list->count++;
            continue;
        }

        // Unknown token
        current_token[0] = *ptr++;
        current_token[1] = '\0';
        strcpy(token_list->tokens[token_list->count].name, current_token);
        token_list->tokens[token_list->count].type = TOKEN_UNKNOWN;
        token_list->count++;
    }
}

void print_tokens(const TokenList *token_list) {
    printf("Tokens:\n");
    for (int i = 0; i < token_list->count; i++) {
        printf("Type: %d, Name: '%s'\n", token_list->tokens[i].type, token_list->tokens[i].name);
    }
}

int is_keyword(const char *word) {
    for (int i = 0; i < sizeof(keywords) / sizeof(keywords[0]); i++) {
        if (strcmp(word, keywords[i]) == 0) {
            return 1; // It is a keyword
        }
    }
    return 0; // Not a keyword
}

int is_number(const char *word) {
    while (*word) {
        if (!isdigit(*word)) {
            return 0; // Not a number
        }
        word++;
    }
    return 1; // It is a number
}

int is_operator(const char *ch) {
    const char *operators = "+-*/%=<>!&|";
    return strchr(operators, *ch) != NULL; // Check if character is an operator
}