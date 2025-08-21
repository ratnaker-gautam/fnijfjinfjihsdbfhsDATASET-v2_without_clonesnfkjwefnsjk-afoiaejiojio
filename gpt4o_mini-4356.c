//GPT-4o-mini DATASET v1.0 Category: Syntax parsing ; Style: safe
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>

#define MAX_LINE_LENGTH 256
#define MAX_TOKEN_LENGTH 64
#define MAX_NUM_TOKENS 100

enum TokenType {
    TOKEN_UNKNOWN,
    TOKEN_KEYWORD,
    TOKEN_IDENTIFIER,
    TOKEN_NUMBER,
    TOKEN_STRING,
    TOKEN_OPERATOR,
    TOKEN_COMMENT
};

struct Token {
    char value[MAX_TOKEN_LENGTH];
    enum TokenType type;
};

struct Token tokens[MAX_NUM_TOKENS];
int token_count = 0;

void clear_token(struct Token* token) {
    memset(token->value, 0, MAX_TOKEN_LENGTH);
    token->type = TOKEN_UNKNOWN;
}

void add_token(const char* value, enum TokenType type) {
    if (token_count < MAX_NUM_TOKENS) {
        strncpy(tokens[token_count].value, value, MAX_TOKEN_LENGTH - 1);
        tokens[token_count].type = type;
        token_count++;
    } else {
        printf("Token limit reached. Unable to add more tokens.\n");
    }
}

int is_keyword(const char* str) {
    const char* keywords[] = {
        "int", "float", "char", "if", "else", "while", "for", "return", "void", "break", 
        "continue", "switch", "case", "default", "typedef", "struct", "union", NULL
    };

    for (int i = 0; keywords[i] != NULL; i++) {
        if (strcmp(str, keywords[i]) == 0) {
            return 1; // It's a keyword
        }
    }
    return 0; // Not a keyword
}

enum TokenType classify_token(const char* token) {
    if (is_keyword(token)) return TOKEN_KEYWORD;
    if (isdigit(token[0])) return TOKEN_NUMBER;
    if (token[0] == '"' && token[strlen(token) - 1] == '"') return TOKEN_STRING;
    if (token[0] == '/' && token[1] == '/') return TOKEN_COMMENT;
    if (isalpha(token[0]) || token[0] == '_') return TOKEN_IDENTIFIER;
    return TOKEN_OPERATOR; // fallback for operators
}

void parse_line(const char* line) {
    char* token = strtok(line, " \t\n");
    while (token != NULL) {
        enum TokenType type = classify_token(token);
        add_token(token, type);
        token = strtok(NULL, " \t\n");
    }
}

void print_tokens() {
    for (int i = 0; i < token_count; i++) {
        printf("Token: %-15s Type: ", tokens[i].value);
        switch (tokens[i].type) {
            case TOKEN_KEYWORD: printf("Keyword\n"); break;
            case TOKEN_IDENTIFIER: printf("Identifier\n"); break;
            case TOKEN_NUMBER: printf("Number\n"); break;
            case TOKEN_STRING: printf("String\n"); break;
            case TOKEN_OPERATOR: printf("Operator\n"); break;
            case TOKEN_COMMENT: printf("Comment\n"); break;
            default: printf("Unknown\n");
        }
    }
}

void reset_parser() {
    token_count = 0;
    memset(tokens, 0, sizeof(tokens));
}

int main() {
    char line[MAX_LINE_LENGTH];

    printf("Enter C code lines (type 'exit' to end):\n");
    
    while (1) {
        // Read a line from stdin
        if (fgets(line, sizeof(line), stdin) == NULL) {
            perror("Error reading line");
            return EXIT_FAILURE;
        }
        
        // Check for exit command
        if (strcmp(line, "exit\n") == 0) {
            break;
        }

        reset_parser();
        parse_line(line);
        print_tokens();
    }

    return EXIT_SUCCESS;
}