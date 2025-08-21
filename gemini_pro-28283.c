//GEMINI-pro DATASET v1.0 Category: Syntax parsing ; Style: complete
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

// Token types
enum TokenType {
    TOKEN_EOF,
    TOKEN_IDENTIFIER,
    TOKEN_NUMBER,
    TOKEN_STRING,
    TOKEN_OPERATOR,
    TOKEN_KEYWORD,
    TOKEN_PUNCTUATOR,
    TOKEN_COMMENT
};

// Token structure
struct Token {
    enum TokenType type;
    char *value;
};

// Lexer state
struct LexerState {
    char *input;
    int index;
    int line;
    int column;
};

// Create a new token
struct Token *new_token(enum TokenType type, char *value) {
    struct Token *token = malloc(sizeof(struct Token));
    token->type = type;
    token->value = value;
    return token;
}

// Free a token
void free_token(struct Token *token) {
    free(token->value);
    free(token);
}

// Initialize the lexer state
struct LexerState *new_lexer_state(char *input) {
    struct LexerState *state = malloc(sizeof(struct LexerState));
    state->input = input;
    state->index = 0;
    state->line = 1;
    state->column = 1;
    return state;
}

// Free the lexer state
void free_lexer_state(struct LexerState *state) {
    free(state);
}

// Get the next character from the input
char next_char(struct LexerState *state) {
    if (state->index >= strlen(state->input)) {
        return '\0';
    } else {
        return state->input[state->index++];
    }
}

// Get the current character from the input
char peek_char(struct LexerState *state) {
    if (state->index >= strlen(state->input)) {
        return '\0';
    } else {
        return state->input[state->index];
    }
}

// Skip whitespace characters
void skip_whitespace(struct LexerState *state) {
    while (isspace(peek_char(state))) {
        if (peek_char(state) == '\n') {
            state->line++;
            state->column = 1;
        } else {
            state->column++;
        }
        next_char(state);
    }
}

// Get the next token from the input
struct Token *get_token(struct LexerState *state) {
    skip_whitespace(state);

    char c = next_char(state);

    switch (c) {
        case '\0':
            return new_token(TOKEN_EOF, NULL);
        case '+':
        case '-':
        case '*':
        case '/':
        case '%':
        case '^':
            return new_token(TOKEN_OPERATOR, strndup(&c, 1));
        case '(':
        case ')':
        case '{':
        case '}':
        case '[':
        case ']':
        case ';':
        case ',':
            return new_token(TOKEN_PUNCTUATOR, strndup(&c, 1));
        case '"':
            {
                char *str = malloc(1);
                int len = 0;
                while ((c = next_char(state)) != '"' && c != '\0') {
                    str = realloc(str, len + 2);
                    str[len++] = c;
                }
                str[len] = '\0';
                return new_token(TOKEN_STRING, str);
            }
        case '\'':
            {
                char *str = malloc(1);
                int len = 0;
                while ((c = next_char(state)) != '\'' && c != '\0') {
                    str = realloc(str, len + 2);
                    str[len++] = c;
                }
                str[len] = '\0';
                return new_token(TOKEN_STRING, str);
            }
        default:
            if (isalpha(c)) {
                char *str = malloc(1);
                int len = 0;
                while (isalnum(c) || c == '_') {
                    str = realloc(str, len + 2);
                    str[len++] = c;
                    c = next_char(state);
                }
                str[len] = '\0';
                return new_token(TOKEN_IDENTIFIER, str);
            } else if (isdigit(c)) {
                char *str = malloc(1);
                int len = 0;
                while (isdigit(c)) {
                    str = realloc(str, len + 2);
                    str[len++] = c;
                    c = next_char(state);
                }
                str[len] = '\0';
                return new_token(TOKEN_NUMBER, str);
            } else {
                return new_token(TOKEN_COMMENT, NULL);
            }
    }
}

// Print the token
void print_token(struct Token *token) {
    switch (token->type) {
        case TOKEN_EOF:
            printf("EOF\n");
            break;
        case TOKEN_IDENTIFIER:
            printf("IDENTIFIER(%s)\n", token->value);
            break;
        case TOKEN_NUMBER:
            printf("NUMBER(%s)\n", token->value);
            break;
        case TOKEN_STRING:
            printf("STRING(%s)\n", token->value);
            break;
        case TOKEN_OPERATOR:
            printf("OPERATOR(%s)\n", token->value);
            break;
        case TOKEN_KEYWORD:
            printf("KEYWORD(%s)\n", token->value);
            break;
        case TOKEN_PUNCTUATOR:
            printf("PUNCTUATOR(%s)\n", token->value);
            break;
        case TOKEN_COMMENT:
            printf("COMMENT\n");
            break;
    }
}

// Main function
int main() {
    // Create the lexer state
    struct LexerState *state = new_lexer_state("int main() { int a = 10; }");

    // Get the first token
    struct Token *token = get_token(state);

    // Print the token
    print_token(token);

    // Get the next token
    token = get_token(state);

    // Print the token
    print_token(token);

    // Continue until the end of the file
    while (token->type != TOKEN_EOF) {
        // Get the next token
        token = get_token(state);

        // Print the token
        print_token(token);
    }

    // Free the token
    free_token(token);

    // Free the lexer state
    free_lexer_state(state);

    return 0;
}