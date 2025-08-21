//GPT-4o-mini DATASET v1.0 Category: Syntax parsing ; Style: creative
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>

#define MAX_LINE_LENGTH 256
#define MAX_TOKENS 100

// Define tokens
typedef enum {
    TOKEN_KEYWORD,
    TOKEN_IDENTIFIER,
    TOKEN_NUMBER,
    TOKEN_OPERATOR,
    TOKEN_STRING,
    TOKEN_UNKNOWN,
    TOKEN_END
} TokenType;

// Structure to represent a token
typedef struct {
    TokenType type;
    char value[MAX_LINE_LENGTH];
} Token;

// Function prototypes
void initialize_tokens(Token *tokens, int size);
int is_keyword(const char *word);
void parse_line(const char *line, Token *tokens, int *token_count);
void print_tokens(Token *tokens, int token_count);
void analyze_tokens(Token *tokens, int token_count);

char *keywords[] = {
    "int", "float", "double", "char", "if", "else", "for", "while",
    "return", "void", "struct", "break", "continue", "switch", "case", 
    "default", "typedef", "static", "extern", "include"
};

int main(int argc, char *argv[]) {
    if (argc != 2) {
        printf("Usage: %s <filename>\n", argv[0]);
        return 1;
    }

    FILE *file = fopen(argv[1], "r");
    if (!file) {
        perror("Could not open file");
        return 1;
    }

    char line[MAX_LINE_LENGTH];
    Token tokens[MAX_TOKENS];
    initialize_tokens(tokens, MAX_TOKENS);
    int total_tokens = 0;

    while (fgets(line, sizeof(line), file)) {
        parse_line(line, tokens, &total_tokens);
    }

    fclose(file);
    print_tokens(tokens, total_tokens);
    analyze_tokens(tokens, total_tokens);

    return 0;
}

// Initialize the tokens
void initialize_tokens(Token *tokens, int size) {
    for (int i = 0; i < size; i++) {
        tokens[i].type = TOKEN_UNKNOWN;
        tokens[i].value[0] = '\0';
    }
}

// Check if a word is a C keyword
int is_keyword(const char *word) {
    int keyword_count = sizeof(keywords) / sizeof(keywords[0]);
    for (int i = 0; i < keyword_count; i++) {
        if (strcmp(word, keywords[i]) == 0) {
            return 1; // True
        }
    }
    return 0; // False
}

// Parse a line into tokens
void parse_line(const char *line, Token *tokens, int *token_count) {
    char *token = strtok(line, " \t\n;(){}[],\"'");
    while (token != NULL && *token_count < MAX_TOKENS) {
        if (is_keyword(token)) {
            tokens[*token_count].type = TOKEN_KEYWORD;
        } else if (isdigit(token[0])) {
            tokens[*token_count].type = TOKEN_NUMBER;
        } else if (token[0] == '\"') {
            tokens[*token_count].type = TOKEN_STRING;
        } else {
            tokens[*token_count].type = TOKEN_IDENTIFIER;
        }
        strcpy(tokens[*token_count].value, token);
        (*token_count)++;
        token = strtok(NULL, " \t\n;(){}[],\"'");
    }
}

// Print the tokens
void print_tokens(Token *tokens, int token_count) {
    printf("\n----- Syntax Tokens -----\n");
    for (int i = 0; i < token_count; i++) {
        printf("Token[%d]: Type = %d, Value = '%s'\n", 
               i, tokens[i].type, tokens[i].value);
    }
}

// Analyze the tokens for basic structure
void analyze_tokens(Token *tokens, int token_count) {
    int identifiers = 0, keywords = 0, numbers = 0, strings = 0;

    for (int i = 0; i < token_count; i++) {
        switch (tokens[i].type) {
            case TOKEN_KEYWORD: keywords++; break;
            case TOKEN_IDENTIFIER: identifiers++; break;
            case TOKEN_NUMBER: numbers++; break;
            case TOKEN_STRING: strings++; break;
            default: break;
        }
    }

    printf("\n----- Syntax Analysis -----\n");
    printf("Keywords: %d\n", keywords);
    printf("Identifiers: %d\n", identifiers);
    printf("Numbers: %d\n", numbers);
    printf("Strings: %d\n", strings);
    printf("Total Tokens: %d\n", token_count);
}