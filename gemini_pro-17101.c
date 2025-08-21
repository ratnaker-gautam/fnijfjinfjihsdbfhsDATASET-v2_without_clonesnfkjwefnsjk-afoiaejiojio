//GEMINI-pro DATASET v1.0 Category: Syntax parsing ; Style: relaxed
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

// Token types
typedef enum {
    TOK_INVALID,
    TOK_EOF,
    TOK_IDENTIFIER,
    TOK_NUMBER,
    TOK_STRING,
    TOK_OPERATOR,
    TOK_PUNCTUATOR,
    TOK_KEYWORD
} TokenType;

// Token structure
typedef struct {
    TokenType type;
    char *value;
} Token;

// Lexer state
typedef struct {
    char *input;
    char *current;
    Token token;
} Lexer;

// Create a new lexer
Lexer *new_lexer(char *input) {
    Lexer *lexer = malloc(sizeof(Lexer));
    lexer->input = input;
    lexer->current = input;
    return lexer;
}

// Free a lexer
void free_lexer(Lexer *lexer) {
    free(lexer->token.value);
    free(lexer);
}

// Get the next token
Token get_token(Lexer *lexer) {
    // Skip whitespace
    while (*lexer->current == ' ' || *lexer->current == '\t' || *lexer->current == '\n' || *lexer->current == '\r') {
        lexer->current++;
    }

    // Check for end of input
    if (*lexer->current == '\0') {
        lexer->token.type = TOK_EOF;
        lexer->token.value = NULL;
        return lexer->token;
    }

    // Check for identifiers
    if (isalpha(*lexer->current) || *lexer->current == '_') {
        char *start = lexer->current;
        while (isalnum(*lexer->current) || *lexer->current == '_') {
            lexer->current++;
        }
        int length = lexer->current - start;
        char *value = malloc(length + 1);
        strncpy(value, start, length);
        value[length] = '\0';
        lexer->token.type = TOK_IDENTIFIER;
        lexer->token.value = value;
        return lexer->token;
    }

    // Check for numbers
    if (isdigit(*lexer->current)) {
        char *start = lexer->current;
        while (isdigit(*lexer->current)) {
            lexer->current++;
        }
        int length = lexer->current - start;
        char *value = malloc(length + 1);
        strncpy(value, start, length);
        value[length] = '\0';
        lexer->token.type = TOK_NUMBER;
        lexer->token.value = value;
        return lexer->token;
    }

    // Check for strings
    if (*lexer->current == '"') {
        char *start = lexer->current + 1;
        while (*lexer->current != '"' && *lexer->current != '\0') {
            lexer->current++;
        }
        int length = lexer->current - start;
        char *value = malloc(length + 1);
        strncpy(value, start, length);
        value[length] = '\0';
        lexer->token.type = TOK_STRING;
        lexer->token.value = value;
        return lexer->token;
    }

    // Check for operators
    if (*lexer->current == '+' || *lexer->current == '-' || *lexer->current == '*' || *lexer->current == '/' || *lexer->current == '=' || *lexer->current == '>' || *lexer->current == '<') {
        char value[2] = {*lexer->current, '\0'};
        lexer->token.type = TOK_OPERATOR;
        lexer->token.value = strdup(value);
        lexer->current++;
        return lexer->token;
    }

    // Check for punctuators
    if (*lexer->current == '(' || *lexer->current == ')' || *lexer->current == '{' || *lexer->current == '}' || *lexer->current == '[' || *lexer->current == ']' || *lexer->current == ',' || *lexer->current == ';') {
        char value[2] = {*lexer->current, '\0'};
        lexer->token.type = TOK_PUNCTUATOR;
        lexer->token.value = strdup(value);
        lexer->current++;
        return lexer->token;
    }

    // Check for keywords
    if (strncmp(lexer->current, "if", 2) == 0) {
        lexer->token.type = TOK_KEYWORD;
        lexer->token.value = strdup("if");
        lexer->current += 2;
        return lexer->token;
    }
    if (strncmp(lexer->current, "else", 4) == 0) {
        lexer->token.type = TOK_KEYWORD;
        lexer->token.value = strdup("else");
        lexer->current += 4;
        return lexer->token;
    }
    if (strncmp(lexer->current, "while", 5) == 0) {
        lexer->token.type = TOK_KEYWORD;
        lexer->token.value = strdup("while");
        lexer->current += 5;
        return lexer->token;
    }
    if (strncmp(lexer->current, "for", 3) == 0) {
        lexer->token.type = TOK_KEYWORD;
        lexer->token.value = strdup("for");
        lexer->current += 3;
        return lexer->token;
    }
    if (strncmp(lexer->current, "return", 6) == 0) {
        lexer->token.type = TOK_KEYWORD;
        lexer->token.value = strdup("return");
        lexer->current += 6;
        return lexer->token;
    }

    // Invalid token
    lexer->token.type = TOK_INVALID;
    lexer->token.value = NULL;
    return lexer->token;
}

// Main function
int main(int argc, char **argv) {
    if (argc != 2) {
        printf("Usage: %s <input file>\n", argv[0]);
        return 1;
    }

    // Open the input file
    FILE *input = fopen(argv[1], "r");
    if (input == NULL) {
        printf("Error: could not open input file\n");
        return 1;
    }

    // Create a lexer
    Lexer *lexer = new_lexer(argv[1]);

    // Get the first token
    Token token = get_token(lexer);

    // Loop through the tokens
    while (token.type != TOK_EOF) {
        // Print the token
        printf("%s\n", token.value);

        // Get the next token
        token = get_token(lexer);
    }

    // Free the lexer
    free_lexer(lexer);

    // Close the input file
    fclose(input);

    return 0;
}