//GPT-4o-mini DATASET v1.0 Category: Syntax parsing ; Style: Claude Shannon
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>

#define MAX_TOKENS 100
#define TOKEN_LENGTH 32
#define MAX_LINE_LENGTH 256

// Enum defining different types of tokens
typedef enum {
    TOKEN_KEYWORD,
    TOKEN_IDENTIFIER,
    TOKEN_OPERATOR,
    TOKEN_INTEGER,
    TOKEN_STRING,
    TOKEN_SYMBOL,
    TOKEN_UNKNOWN
} TokenType;

// Structure to hold token details
typedef struct {
    char value[TOKEN_LENGTH];
    TokenType type;
} Token;

// Function to determine if a string is a keyword
int is_keyword(const char *str) {
    const char *keywords[] = {
        "int", "float", "double", "char", "return", "if", "else", "while", 
        "for", "break", "continue", "void", "struct", "typedef", "static"
    };
    for (int i = 0; i < sizeof(keywords) / sizeof(keywords[0]); i++) {
        if (strcmp(str, keywords[i]) == 0) {
            return 1;
        }
    }
    return 0;
}

// Function to check if a character is an operator
int is_operator(char c) {
    return (c == '+' || c == '-' || c == '*' || c == '/' ||
            c == '=' || c == '<' || c == '>' || c == '!');
}

// Function to parse and tokenize a line of C code
int tokenize_line(const char *line, Token tokens[MAX_TOKENS]) {
    int token_count = 0;
    char current_token[TOKEN_LENGTH];
    int pos = 0;

    for (int i = 0; line[i] != '\0' && token_count < MAX_TOKENS; i++) {
        if (isspace(line[i])) {
            if (pos > 0) {
                current_token[pos] = '\0';
                if (is_keyword(current_token)) {
                    tokens[token_count++] = (Token){ .type = TOKEN_KEYWORD, .value = "" };
                } else if (isdigit(current_token[0])) {
                    tokens[token_count++] = (Token){ .type = TOKEN_INTEGER, .value = "" };
                } else if (current_token[0] == '"') {
                    tokens[token_count++] = (Token){ .type = TOKEN_STRING, .value = "" };
                } else {
                    tokens[token_count++] = (Token){ .type = TOKEN_IDENTIFIER, .value = "" };
                }
                strcpy(tokens[token_count - 1].value, current_token);
                pos = 0;
            }
        } else if (is_operator(line[i])) {
            if (pos > 0) {
                current_token[pos] = '\0';
                tokens[token_count++] = (Token){ .type = TOKEN_UNKNOWN, .value = "" };
                strcpy(tokens[token_count - 1].value, current_token);
                pos = 0;
            }
            tokens[token_count++] = (Token){ .type = TOKEN_OPERATOR, .value = "" };
            tokens[token_count - 1].value[0] = line[i];
            tokens[token_count - 1].value[1] = '\0';
        } else {
            current_token[pos++] = line[i];
        }
    }

    if (pos > 0) {
        current_token[pos] = '\0';
        if (is_keyword(current_token)) {
            tokens[token_count++] = (Token){ .type = TOKEN_KEYWORD, .value = "" };
        } else if (isdigit(current_token[0])) {
            tokens[token_count++] = (Token){ .type = TOKEN_INTEGER, .value = "" };
        } else {
            tokens[token_count++] = (Token){ .type = TOKEN_IDENTIFIER, .value = "" };
        }
        strcpy(tokens[token_count - 1].value, current_token);
    }

    return token_count;
}

// Function to print tokens
void print_tokens(Token tokens[], int count) {
    for (int i = 0; i < count; i++) {
        printf("Token: %-20s Type: %d\n", tokens[i].value, tokens[i].type);
    }
}

int main() {
    char line[MAX_LINE_LENGTH];
    Token tokens[MAX_TOKENS];

    printf("Enter a line of C code (type 'exit' to quit):\n");
    while (1) {
        // Read a line of code
        fgets(line, sizeof(line), stdin);
        line[strcspn(line, "\n")] = 0; // Remove newline character

        if (strcmp(line, "exit") == 0) {
            break;
        }

        // Tokenizing the input line
        int token_count = tokenize_line(line, tokens);

        // Printing tokens
        print_tokens(tokens, token_count);
    }

    return 0;
}