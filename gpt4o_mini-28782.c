//GPT-4o-mini DATASET v1.0 Category: Syntax parsing ; Style: detailed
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
    TOKEN_STRING,
    TOKEN_OPERATOR,
    TOKEN_KEYWORD,
    TOKEN_UNKNOWN
} TokenType;

typedef struct {
    TokenType type;
    char value[MAX_TOKEN_LENGTH];
} Token;

const char *keywords[] = {
    "int", "float", "double", "char", "return",
    "if", "else", "for", "while", "break", 
    "continue", "void", 
    NULL
};

int is_keyword(const char *word) {
    for (int i = 0; keywords[i] != NULL; i++) {
        if (strcmp(word, keywords[i]) == 0) {
            return 1;
        }
    }
    return 0;
}

int is_operator(char ch) {
    return (ch == '+' || ch == '-' || ch == '*' || ch == '/' || ch == '=' || ch == '>' || ch == '<' || 
            ch == '&' || ch == '|' || ch == '!' || ch == '%' || ch == '^' || ch == '~');
}

int is_number(const char *str) {
    for (int i = 0; str[i] != '\0'; i++) {
        if (!isdigit(str[i]) && str[i] != '.') {
            return 0;
        }
    }
    return 1;
}

void tokenize_line(char *line, Token *tokens, int *token_count) {
    char *ptr = line;
    char current_token[MAX_TOKEN_LENGTH] = {0};
    int current_index = 0;
    
    while (*ptr) {
        if (isspace(*ptr)) {
            if (current_index > 0) {
                current_token[current_index] = '\0';
                if (is_keyword(current_token)) {
                    tokens[*token_count].type = TOKEN_KEYWORD;
                } else if (is_number(current_token)) {
                    tokens[*token_count].type = TOKEN_NUMBER;
                } else {
                    tokens[*token_count].type = TOKEN_IDENTIFIER;
                }
                strcpy(tokens[*token_count].value, current_token);
                (*token_count)++;
                current_index = 0;
            }
            ptr++;
        } else if (is_operator(*ptr)) {
            if (current_index > 0) {
                current_token[current_index] = '\0';
                tokens[*token_count].type = (is_keyword(current_token) ? TOKEN_KEYWORD : TOKEN_IDENTIFIER);
                strcpy(tokens[*token_count].value, current_token);
                (*token_count)++;
                current_index = 0;
            }
            current_token[0] = *ptr;
            current_token[1] = '\0';
            tokens[*token_count].type = TOKEN_OPERATOR;
            strcpy(tokens[*token_count].value, current_token);
            (*token_count)++;
            ptr++;
        } else if (*ptr == '\"') {
            ptr++;
            current_index = 0;
            while (*ptr && *ptr != '\"') {
                current_token[current_index++] = *ptr++;
            }
            if (*ptr == '\"') {
                current_token[current_index] = '\0';
                tokens[*token_count].type = TOKEN_STRING;
                strcpy(tokens[*token_count].value, current_token);
                (*token_count)++;
                ptr++;
            }
        } else {
            current_token[current_index++] = *ptr++;
        }
    }
    if (current_index > 0) {
        current_token[current_index] = '\0';
        tokens[*token_count].type = (is_keyword(current_token) ? TOKEN_KEYWORD : TOKEN_IDENTIFIER);
        strcpy(tokens[*token_count].value, current_token);
        (*token_count)++;
    }
}

void print_tokens(Token *tokens, int token_count) {
    printf("Tokens:\n");
    for (int i = 0; i < token_count; i++) {
        printf("Type: ");
        switch (tokens[i].type) {
            case TOKEN_IDENTIFIER: printf("Identifier"); break;
            case TOKEN_NUMBER: printf("Number"); break;
            case TOKEN_STRING: printf("String"); break;
            case TOKEN_OPERATOR: printf("Operator"); break;
            case TOKEN_KEYWORD: printf("Keyword"); break;
            default: printf("Unknown");
        }
        printf(", Value: \"%s\"\n", tokens[i].value);
    }
}

int main() {
    char line[MAX_LINE_LENGTH];
    Token tokens[MAX_NUM_TOKENS];
    int token_count;

    printf("Enter C syntax code (Type 'exit' to stop):\n");
    
    while (1) {
        token_count = 0;
        
        // Reading a line of C code.
        if (fgets(line, sizeof(line), stdin) == NULL) break;

        // Exit command.
        if (strcmp(line, "exit\n") == 0) break;

        // Tokenize the line.
        tokenize_line(line, tokens, &token_count);

        // Print tokens.
        print_tokens(tokens, token_count);
    }
    
    return 0;
}