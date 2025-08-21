//Code Llama-13B DATASET v1.0 Category: Syntax parsing ; Style: authentic
// A unique C syntax parsing example program

#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_TOKENS 100
#define MAX_LINE_LEN 100

// Token structure
typedef struct {
    char type;
    char value[MAX_LINE_LEN];
} Token;

// Token types
enum {
    TOKEN_IDENTIFIER,
    TOKEN_KEYWORD,
    TOKEN_INTEGER,
    TOKEN_FLOAT,
    TOKEN_STRING,
    TOKEN_CHAR,
    TOKEN_EOF
};

// Tokenizer function
int tokenize(char *line, Token *tokens) {
    int i = 0;
    while (*line != '\0') {
        // Skip whitespace
        while (isspace(*line)) {
            line++;
        }

        // Check for end of line
        if (*line == '\0') {
            tokens[i].type = TOKEN_EOF;
            return i;
        }

        // Check for identifier
        if (isalpha(*line) || *line == '_') {
            tokens[i].type = TOKEN_IDENTIFIER;
            strcpy(tokens[i].value, line);
            while (isalnum(*line) || *line == '_') {
                line++;
            }
            i++;
            continue;
        }

        // Check for keyword
        if (iskeyword(line)) {
            tokens[i].type = TOKEN_KEYWORD;
            strcpy(tokens[i].value, line);
            while (isalnum(*line) || *line == '_') {
                line++;
            }
            i++;
            continue;
        }

        // Check for integer
        if (isdigit(*line)) {
            tokens[i].type = TOKEN_INTEGER;
            strcpy(tokens[i].value, line);
            while (isdigit(*line)) {
                line++;
            }
            i++;
            continue;
        }

        // Check for float
        if (isdigit(*line) && *(line+1) == '.') {
            tokens[i].type = TOKEN_FLOAT;
            strcpy(tokens[i].value, line);
            while (isdigit(*line) || *line == '.') {
                line++;
            }
            i++;
            continue;
        }

        // Check for string
        if (*line == '"') {
            tokens[i].type = TOKEN_STRING;
            strcpy(tokens[i].value, line);
            while (*line != '"') {
                line++;
            }
            i++;
            continue;
        }

        // Check for char
        if (*line == '\'') {
            tokens[i].type = TOKEN_CHAR;
            strcpy(tokens[i].value, line);
            while (*line != '\'') {
                line++;
            }
            i++;
            continue;
        }

        // Invalid token
        fprintf(stderr, "Invalid token: %c\n", *line);
        return -1;
    }
    return i;
}

// Keyword check function
int iskeyword(char *line) {
    if (strcmp(line, "if") == 0) {
        return 1;
    }
    if (strcmp(line, "else") == 0) {
        return 1;
    }
    if (strcmp(line, "while") == 0) {
        return 1;
    }
    if (strcmp(line, "for") == 0) {
        return 1;
    }
    if (strcmp(line, "int") == 0) {
        return 1;
    }
    if (strcmp(line, "float") == 0) {
        return 1;
    }
    if (strcmp(line, "char") == 0) {
        return 1;
    }
    if (strcmp(line, "void") == 0) {
        return 1;
    }
    if (strcmp(line, "return") == 0) {
        return 1;
    }
    return 0;
}

// Main function
int main() {
    char line[MAX_LINE_LEN];
    Token tokens[MAX_TOKENS];
    int i, n;

    // Read input
    while (fgets(line, MAX_LINE_LEN, stdin) != NULL) {
        // Tokenize line
        n = tokenize(line, tokens);
        if (n < 0) {
            return 1;
        }

        // Print tokens
        for (i = 0; i < n; i++) {
            printf("%s ", tokens[i].value);
        }
        printf("\n");
    }

    return 0;
}