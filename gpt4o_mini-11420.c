//GPT-4o-mini DATASET v1.0 Category: Syntax parsing ; Style: careful
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_LENGTH 256

// Token types
typedef enum {
    TOKEN_IDENTIFIER,
    TOKEN_NUMBER,
    TOKEN_OPERATOR,
    TOKEN_PUNCTUATION,
    TOKEN_KEYWORD,
    TOKEN_UNKNOWN,
    TOKEN_EOF
} TokenType;

// Struct to represent a token
typedef struct {
    TokenType type;
    char value[MAX_LENGTH];
} Token;

// Keywords supported
const char *keywords[] = {
    "int", "float", "char", "if", "else", "while", "return", NULL
};

// Function prototypes
Token get_next_token(const char **input);
void parse_expression(const char **input);
void parse_statement(const char **input);
void parse_declaration(const char **input);
void parse_block(const char **input);
int is_keyword(const char *word);

int main() {
    const char *source_code =
        "int main() {\n"
        "    int a = 5;\n"
        "    float b = 3.14;\n"
        "    if (a < 10) {\n"
        "        b = b + 1.0;\n"
        "    }\n"
        "    return 0;\n"
        "}\n";

    const char *current_position = source_code;

    while (1) {
        Token token = get_next_token(&current_position);
        if (token.type == TOKEN_EOF) break;

        printf("Token: Type: %d, Value: %s\n", token.type, token.value);

        if (token.type == TOKEN_KEYWORD) {
            parse_statement(&current_position);
        }
    }

    return 0;
}

// Function to identify the next token in the input
Token get_next_token(const char **input) {
    Token token;
    token.type = TOKEN_UNKNOWN;
    token.value[0] = '\0';

    while (**input != '\0' && (**input == ' ' || **input == '\n' || **input == '\t')) {
        (*input)++;
    }

    if (**input == '\0') {
        token.type = TOKEN_EOF;
        return token;
    }

    if (isalpha(**input)) {
        char *start = (char *)*input;
        while (isalnum(**input) || **input == '_') {
            (*input)++;
        }
        size_t len = *input - start;
        strncpy(token.value, start, len);
        token.value[len] = '\0';
        
        if (is_keyword(token.value)) {
            token.type = TOKEN_KEYWORD;
        } else {
            token.type = TOKEN_IDENTIFIER;
        }
        return token;
    }

    if (isdigit(**input)) {
        char *start = (char *)*input;
        while (isdigit(**input)) {
            (*input)++;
        }
        size_t len = *input - start;
        strncpy(token.value, start, len);
        token.value[len] = '\0';
        token.type = TOKEN_NUMBER;
        return token;
    }

    if (strchr("+-*/=<>", **input) != NULL) {
        token.type = TOKEN_OPERATOR;
        token.value[0] = **input;
        token.value[1] = '\0';
        (*input)++;
        return token;
    }

    if (strchr(";{}()", **input) != NULL) {
        token.type = TOKEN_PUNCTUATION;
        token.value[0] = **input;
        token.value[1] = '\0';
        (*input)++;
        return token;
    }

    token.type = TOKEN_UNKNOWN;
    token.value[0] = **input;
    token.value[1] = '\0';
    (*input)++;
    return token;
}

// Check if a word is a keyword
int is_keyword(const char *word) {
    const char **kw = keywords;
    while (*kw != NULL) {
        if (strcmp(*kw, word) == 0) return 1;
        kw++;
    }
    return 0;
}

// Parse a statement from the input
void parse_statement(const char **input) {
    // Simple parser to demonstrate
    if (strncmp(*input, "if", 2) == 0) {
        printf("Parsing an if statement\n");
        *input += 2; // Move past "if"
        // Add more parsing logic as needed...
    } else if (strncmp(*input, "return", 6) == 0) {
        printf("Parsing a return statement\n");
        *input += 6; // Move past "return"
        // Add more parsing logic as needed...
    }
}

// Additional parsing functions can be added here to enhance the parser...