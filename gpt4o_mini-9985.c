//GPT-4o-mini DATASET v1.0 Category: Syntax parsing ; Style: imaginative
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_BUFFER 1024
#define MAX_TOKENS 100

typedef enum {
    TOKEN_IDENTIFIER,
    TOKEN_NUMBER,
    TOKEN_OPERATOR,
    TOKEN_SYMBOL,
    TOKEN_KEYWORD,
    TOKEN_UNKNOWN
} TokenType;

typedef struct {
    char *value;
    TokenType type;
} Token;

const char *keywords[] = {
    "if", "else", "while", "for", "return", 
    "int", "float", "void", "char", "double"
};

int is_keyword(const char *word) {
    for (int i = 0; i < sizeof(keywords) / sizeof(keywords[0]); i++) {
        if (strcmp(word, keywords[i]) == 0) {
            return 1;
        }
    }
    return 0;
}

Token create_token(const char *value, TokenType type) {
    Token token;
    token.value = strdup(value);
    token.type = type;
    return token;
}

void free_token(Token *token) {
    free(token->value);
}

void print_token(Token token) {
    const char *type_names[] = {
        "IDENTIFIER", "NUMBER", "OPERATOR", "SYMBOL", "KEYWORD", "UNKNOWN"
    };
    printf("Token: '%s' Type: %s\n", token.value, type_names[token.type]);
}

void parse_line(const char *line) {
    char buffer[MAX_BUFFER];
    int index = 0, token_count = 0;
    Token tokens[MAX_TOKENS];

    for (int i = 0; line[i] != '\0'; i++) {
        if (line[i] == ' ' || line[i] == '\n' || line[i] == '\t' || line[i] == ';') {
            if (index > 0) {
                buffer[index] = '\0';
                TokenType type = (isdigit(buffer[0]) ? TOKEN_NUMBER : 
                                (is_keyword(buffer) ? TOKEN_KEYWORD : TOKEN_IDENTIFIER));
                tokens[token_count++] = create_token(buffer, type);
                index = 0;
            }
            if (line[i] == ';') {
                tokens[token_count++] = create_token(";", TOKEN_SYMBOL);
            }
        } else if (strchr("+-*/%=<>!", line[i]) != NULL) {
            if (index > 0) {
                buffer[index] = '\0';
                TokenType type = (isdigit(buffer[0]) ? TOKEN_NUMBER : 
                                (is_keyword(buffer) ? TOKEN_KEYWORD : TOKEN_IDENTIFIER));
                tokens[token_count++] = create_token(buffer, type);
                index = 0;
            }
            buffer[0] = line[i];
            buffer[1] = '\0';
            tokens[token_count++] = create_token(buffer, TOKEN_OPERATOR);
        } else {
            buffer[index++] = line[i];
        }
    }

    if (index > 0) {
        buffer[index] = '\0';
        TokenType type = (isdigit(buffer[0]) ? TOKEN_NUMBER : 
                        (is_keyword(buffer) ? TOKEN_KEYWORD : TOKEN_IDENTIFIER));
        tokens[token_count++] = create_token(buffer, type);
    }

    for (int i = 0; i < token_count; i++) {
        print_token(tokens[i]);
        free_token(&tokens[i]);
    }
}

int main() {
    char line[MAX_BUFFER];

    printf("Welcome to the C Syntax Parser!\n");
    printf("Type a line of code and press enter (Type \"exit\" to quit):\n");

    while (1) {
        printf("> ");
        fgets(line, sizeof(line), stdin);
        
        if (strcmp(line, "exit\n") == 0) {
            break;
        }
        
        parse_line(line);
    }

    printf("Thank you for using the C Syntax Parser!\n");
    return 0;
}