//GEMINI-pro DATASET v1.0 Category: Syntax parsing ; Style: excited
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

// Token types
enum TokenType {
    TOKEN_EOF,
    TOKEN_IDENTIFIER,
    TOKEN_NUMBER,
    TOKEN_STRING,
    TOKEN_KEYWORD,
    TOKEN_SYMBOL,
    TOKEN_ERROR
};

// Token structure
typedef struct Token {
    enum TokenType type;
    char* value;
} Token;

// Parser structure
typedef struct Parser {
    char* input;
    int input_length;
    int current_pos;
    Token current_token;
} Parser;

// Function to create a new parser
Parser* new_parser(char* input, int input_length) {
    Parser* parser = malloc(sizeof(Parser));
    parser->input = input;
    parser->input_length = input_length;
    parser->current_pos = 0;
    parser->current_token = (Token){TOKEN_EOF, ""};
    return parser;
}

// Function to destroy a parser
void destroy_parser(Parser* parser) {
    free(parser->input);
    free(parser);
}

// Function to get the next token
Token get_next_token(Parser* parser) {
    // Skip whitespace
    while (parser->current_pos < parser->input_length && isspace(parser->input[parser->current_pos])) {
        parser->current_pos++;
    }

    // Check for end of input
    if (parser->current_pos >= parser->input_length) {
        return (Token){TOKEN_EOF, ""};
    }

    // Check for identifiers
    if (isalpha(parser->input[parser->current_pos])) {
        int start_pos = parser->current_pos;
        while (parser->current_pos < parser->input_length && isalpha(parser->input[parser->current_pos])) {
            parser->current_pos++;
        }
        int length = parser->current_pos - start_pos;
        char* value = malloc(length + 1);
        strncpy(value, parser->input + start_pos, length);
        value[length] = '\0';
        return (Token){TOKEN_IDENTIFIER, value};
    }

    // Check for numbers
    if (isdigit(parser->input[parser->current_pos])) {
        int start_pos = parser->current_pos;
        while (parser->current_pos < parser->input_length && isdigit(parser->input[parser->current_pos])) {
            parser->current_pos++;
        }
        int length = parser->current_pos - start_pos;
        char* value = malloc(length + 1);
        strncpy(value, parser->input + start_pos, length);
        value[length] = '\0';
        return (Token){TOKEN_NUMBER, value};
    }

    // Check for strings
    if (parser->input[parser->current_pos] == '"') {
        int start_pos = parser->current_pos;
        parser->current_pos++;
        while (parser->current_pos < parser->input_length && parser->input[parser->current_pos] != '"') {
            parser->current_pos++;
        }
        int length = parser->current_pos - start_pos - 1;
        char* value = malloc(length + 1);
        strncpy(value, parser->input + start_pos + 1, length);
        value[length] = '\0';
        parser->current_pos++;
        return (Token){TOKEN_STRING, value};
    }

    // Check for keywords
    static char* keywords[] = {"if", "else", "while", "for", "return", "break", "continue"};
    for (int i = 0; i < sizeof(keywords) / sizeof(keywords[0]); i++) {
        int length = strlen(keywords[i]);
        if (strncmp(parser->input + parser->current_pos, keywords[i], length) == 0) {
            parser->current_pos += length;
            return (Token){TOKEN_KEYWORD, keywords[i]};
        }
    }

    // Check for symbols
    static char* symbols[] = {"+", "-", "*", "/", "=", "(", ")", "{", "}", "[", "]", ";", ","};
    for (int i = 0; i < sizeof(symbols) / sizeof(symbols[0]); i++) {
        int length = strlen(symbols[i]);
        if (strncmp(parser->input + parser->current_pos, symbols[i], length) == 0) {
            parser->current_pos += length;
            return (Token){TOKEN_SYMBOL, symbols[i]};
        }
    }

    // Error
    parser->current_pos++;
    return (Token){TOKEN_ERROR, ""};
}

// Function to parse an expression
int parse_expression(Parser* parser) {
    // Get the next token
    Token token = get_next_token(parser);

    // Check for identifier
    if (token.type == TOKEN_IDENTIFIER) {
        // Get the next token
        token = get_next_token(parser);

        // Check for assignment
        if (token.type == TOKEN_SYMBOL && strcmp(token.value, "=") == 0) {
            // Get the next token
            token = get_next_token(parser);

            // Parse the expression
            int value = parse_expression(parser);

            // Check for error
            if (token.type == TOKEN_ERROR) {
                return -1;
            }

            // Return the value
            return value;
        }

        // Check for error
        if (token.type != TOKEN_SYMBOL) {
            return -1;
        }
    }

    // Check for number
    if (token.type == TOKEN_NUMBER) {
        // Return the value
        return atoi(token.value);
    }

    // Check for error
    return -1;
}

// Function to parse a statement
int parse_statement(Parser* parser) {
    // Get the next token
    Token token = get_next_token(parser);

    // Check for expression
    if (token.type == TOKEN_IDENTIFIER || token.type == TOKEN_NUMBER) {
        // Parse the expression
        int value = parse_expression(parser);

        // Check for error
        if (value == -1) {
            return -1;
        }

        // Get the next token
        token = get_next_token(parser);

        // Check for semicolon
        if (token.type != TOKEN_SYMBOL || strcmp(token.value, ";") != 0) {
            return -1;
        }

        // Return the value
        return value;
    }

    // Check for error
    return -1;
}

// Function to parse a program
int parse_program(Parser* parser) {
    // Get the next token
    Token token = get_next_token(parser);

    // Check for end of input
    if (token.type == TOKEN_EOF) {
        return 0;
    }

    // Parse the statement
    int result = parse_statement(parser);

    // Check for error
    if (result == -1) {
        return -1;
    }

    // Parse the rest of the program
    return parse_program(parser);
}

int main() {
    // Create a parser
    Parser* parser = new_parser("1 + 2; 3 * 4;", strlen("1 + 2; 3 * 4;"));

    // Parse the program
    int result = parse_program(parser);

    // Check for error
    if (result == -1) {
        printf("Error parsing program.\n");
        return -1;
    }

    // Destroy the parser
    destroy_parser(parser);

    // Return the result
    return 0;
}