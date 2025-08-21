//GPT-4o-mini DATASET v1.0 Category: Syntax parsing ; Style: puzzling
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>

#define MAX_LENGTH 256
#define MAX_TOKENS 128

typedef enum {
    TOKEN_IDENTIFIER,
    TOKEN_NUMBER,
    TOKEN_SYMBOL,
    TOKEN_STRING,
    TOKEN_EOF,
    TOKEN_UNKNOWN
} TokenType;

typedef struct {
    TokenType type;
    char value[MAX_LENGTH];
} Token;

// Forward declarations
Token get_next_token(const char **src);
void parse_identifiers(const char *src);
void parse_numbers(const char *src);
void parse_symbols(const char *src);
void parse_strings(const char *src);
void print_token(Token token);

int main() {
    const char *source_code = "int main() {\n"
                              "    printf(\"Hello, World!\\n\");\n"
                              "    int x = 42;\n"
                              "    if (x > 0) {\n"
                              "        x++;\n"
                              "    }\n"
                              "    return 0;\n"
                              "}\n";

    printf("Parsing the following code:\n%s\n", source_code);

    const char *src = source_code;
    Token token;

    do {
        token = get_next_token(&src);
        print_token(token);
    } while (token.type != TOKEN_EOF);

    return 0;
}

Token get_next_token(const char **src) {
    Token token;
    token.type = TOKEN_UNKNOWN;
    size_t i = 0;

    // Skip whitespace
    while (isspace(**src)) (*src)++;

    // End of file
    if (**src == '\0') {
        token.type = TOKEN_EOF;
        return token;
    }

    // Parse identifiers and keywords
    if (isalpha(**src) || **src == '_') {
        while (isalnum(**src) || **src == '_') {
            token.value[i++] = **src;
            (*src)++;
        }
        token.value[i] = '\0';
        token.type = TOKEN_IDENTIFIER;
        return token;
    }

    // Parse numbers
    if (isdigit(**src)) {
        while (isdigit(**src)) {
            token.value[i++] = **src;
            (*src)++;
        }
        token.value[i] = '\0';
        token.type = TOKEN_NUMBER;
        return token;
    }

    // Parse string literals
    if (**src == '"') {
        (*src)++; // skip initial quote
        while (**src != '"' && **src != '\0') {
            if (**src == '\\') { // handle escape sequences
                token.value[i++] = **src;
                (*src)++;
            }
            token.value[i++] = **src;
            (*src)++;
        }
        if (**src == '"') {
            (*src)++; // skip closing quote
        }
        token.value[i] = '\0';
        token.type = TOKEN_STRING;
        return token;
    }

    // Parse symbols and operators
    token.value[i++] = **src;
    token.value[i] = '\0';
    token.type = TOKEN_SYMBOL;
    (*src)++;

    return token;
}

void print_token(Token token) {
    switch (token.type) {
        case TOKEN_IDENTIFIER:
            printf("Identifier: %s\n", token.value);
            break;
        case TOKEN_NUMBER:
            printf("Number: %s\n", token.value);
            break;
        case TOKEN_SYMBOL:
            printf("Symbol: %s\n", token.value);
            break;
        case TOKEN_STRING:
            printf("String: %s\n", token.value);
            break;
        case TOKEN_EOF:
            printf("End of File\n");
            break;
        case TOKEN_UNKNOWN:
        default:
            printf("Unknown token\n");
            break;
    }
}

void parse_identifiers(const char *src) {
    // Additional implementation for parsing identifiers (if needed)
}

void parse_numbers(const char *src) {
    // Additional implementation for parsing numbers (if needed)
}

void parse_symbols(const char *src) {
    // Additional implementation for parsing symbols (if needed)
}

void parse_strings(const char *src) {
    // Additional implementation for parsing strings (if needed)
}