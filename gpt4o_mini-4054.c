//GPT-4o-mini DATASET v1.0 Category: Syntax parsing ; Style: satisfied
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>

#define MAX_LINE_LENGTH 1024
#define MAX_IDENTIFIER_LENGTH 64
#define MAX_KEYWORDS 32

const char *keywords[MAX_KEYWORDS] = {
    "int", "float", "double", "char", "void", "if", "else", "for",
    "while", "return", "break", "continue", "switch", "case", "default",
    "struct", "typedef", "static", "extern", "unsigned", "signed", "const",
    "volatile", "enum", "goto", "sizeof", "do", "break", "include"
};

typedef enum {
    TOKEN_IDENTIFIER,
    TOKEN_NUMBER,
    TOKEN_KEYWORD,
    TOKEN_OPERATOR,
    TOKEN_SEPARATOR,
    TOKEN_UNKNOWN
} TokenType;

typedef struct {
    TokenType type;
    char value[MAX_IDENTIFIER_LENGTH];
} Token;

void initialize_token(Token *token) {
    token->type = TOKEN_UNKNOWN;
    memset(token->value, 0, MAX_IDENTIFIER_LENGTH);
}

int is_keyword(const char *identifier) {
    for (int i = 0; i < MAX_KEYWORDS; i++) {
        if (strcmp(identifier, keywords[i]) == 0) {
            return 1;
        }
    }
    return 0;
}

int is_operator(char c) {
    return (c == '+' || c == '-' || c == '*' || c == '/' || c == '=' ||
            c == '<' || c == '>' || c == '!' || c == '&' || c == '|');
}

int is_separator(char c) {
    return (c == ';' || c == ',' || c == '(' || c == ')' || c == '{' ||
            c == '}' || c == '[' || c == ']');
}

void tokenize_line(const char *line) {
    Token current_token;
    initialize_token(&current_token);

    int i = 0;
    while (line[i] != '\0') {
        if (isspace(line[i])) {
            i++;
            continue;
        }

        if (isalpha(line[i]) || line[i] == '_') {
            int start = i;
            while (isalnum(line[i]) || line[i] == '_') {
                i++;
            }
            strncpy(current_token.value, &line[start], i - start);
            current_token.value[i - start] = '\0'; // Null-terminate the string

            current_token.type = is_keyword(current_token.value) ? TOKEN_KEYWORD : TOKEN_IDENTIFIER;

        } else if (isdigit(line[i])) {
            int start = i;
            while (isdigit(line[i])) {
                i++;
            }
            strncpy(current_token.value, &line[start], i - start);
            current_token.value[i - start] = '\0'; // Null-terminate the string
            current_token.type = TOKEN_NUMBER;

        } else if (is_operator(line[i])) {
            current_token.value[0] = line[i];
            current_token.value[1] = '\0';
            current_token.type = TOKEN_OPERATOR;
            i++;

        } else if (is_separator(line[i])) {
            current_token.value[0] = line[i];
            current_token.value[1] = '\0';
            current_token.type = TOKEN_SEPARATOR;
            i++;

        } else {
            current_token.value[0] = line[i];
            current_token.value[1] = '\0';
            current_token.type = TOKEN_UNKNOWN;
            i++;
        }
        
        // Print the token
        switch (current_token.type) {
            case TOKEN_IDENTIFIER:
                printf("Identifier: %s\n", current_token.value);
                break;
            case TOKEN_NUMBER:
                printf("Number: %s\n", current_token.value);
                break;
            case TOKEN_KEYWORD:
                printf("Keyword: %s\n", current_token.value);
                break;
            case TOKEN_OPERATOR:
                printf("Operator: %s\n", current_token.value);
                break;
            case TOKEN_SEPARATOR:
                printf("Separator: %s\n", current_token.value);
                break;
            case TOKEN_UNKNOWN:
                printf("Unknown: %s\n", current_token.value);
                break;
        }
        
        initialize_token(&current_token); // Reset the token for the next
    }
}

int main() {
    char line[MAX_LINE_LENGTH];

    printf("Enter C code line by line (end with 'exit'):\n");

    while (1) {
        fgets(line, sizeof(line), stdin);
        if (strcmp(line, "exit\n") == 0) {
            break;
        }
        printf("Tokenizing line: %s", line);
        tokenize_line(line);
    }

    printf("Tokenization complete.\n");
    return 0;
}