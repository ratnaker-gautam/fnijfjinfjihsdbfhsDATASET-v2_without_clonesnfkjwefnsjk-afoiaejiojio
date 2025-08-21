//GPT-4o-mini DATASET v1.0 Category: Syntax parsing ; Style: paranoid
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_TOKEN_LENGTH 50
#define MAX_INPUT_LENGTH 1024
#define MAX_NUM_TOKENS 100

typedef enum {
    TOKEN_INT,
    TOKEN_FLOAT,
    TOKEN_IDENTIFIER,
    TOKEN_ASSIGN,
    TOKEN_SEMICOLON,
    TOKEN_PLUS,
    TOKEN_MINUS,
    TOKEN_STAR,
    TOKEN_SLASH,
    TOKEN_LPAREN,
    TOKEN_RPAREN,
    TOKEN_UNKNOWN,
    TOKEN_EOF
} TokenType;

typedef struct {
    TokenType type;
    char value[MAX_TOKEN_LENGTH];
} Token;

typedef struct {
    Token tokens[MAX_NUM_TOKENS];
    int current;
    int total;
} TokenStream;

void init_token_stream(TokenStream* ts) {
    ts->current = 0;
    ts->total = 0;
}

void add_token(TokenStream* ts, TokenType type, const char* value) {
    if (ts->total < MAX_NUM_TOKENS) {
        ts->tokens[ts->total].type = type;
        strncpy(ts->tokens[ts->total].value, value, MAX_TOKEN_LENGTH - 1);
        ts->tokens[ts->total].value[MAX_TOKEN_LENGTH - 1] = '\0'; // Null terminate
        ts->total++;
    } else {
        fprintf(stderr, "Token stream overflow! Too many tokens.\n");
        exit(EXIT_FAILURE);
    }
}

Token get_current_token(TokenStream* ts) {
    if (ts->current < ts->total) {
        return ts->tokens[ts->current];
    }
    Token eof_token = {TOKEN_EOF, ""};
    return eof_token;
}

void next_token(TokenStream* ts) {
    if (ts->current < ts->total) {
        ts->current++;
    }
}

int is_digit(char c) {
    return c >= '0' && c <= '9';
}

int is_alpha(char c) {
    return (c >= 'a' && c <= 'z') || (c >= 'A' && c <= 'Z') || c == '_';
}

void parse_input(const char* input, TokenStream* ts) {
    int len = strlen(input);
    for (int i = 0; i < len; i++) {
        if (is_digit(input[i])) {
            int start = i;
            while (i < len && (is_digit(input[i]) || input[i] == '.')) {
                i++;
            }
            char token_value[MAX_TOKEN_LENGTH];
            strncpy(token_value, input + start, i - start);
            token_value[i - start] = '\0';
            add_token(ts, strchr(token_value, '.') ? TOKEN_FLOAT : TOKEN_INT, token_value);
            i--; // Adjust for the outer loop
        } else if (is_alpha(input[i])) {
            int start = i;
            while (i < len && (is_alpha(input[i]) || is_digit(input[i]))) {
                i++;
            }
            char token_value[MAX_TOKEN_LENGTH];
            strncpy(token_value, input + start, i - start);
            token_value[i - start] = '\0';
            add_token(ts, TOKEN_IDENTIFIER, token_value);
            i--; // Adjust for the outer loop
        } else {
            switch (input[i]) {
                case '=':
                    add_token(ts, TOKEN_ASSIGN, "=");
                    break;
                case ';':
                    add_token(ts, TOKEN_SEMICOLON, ";");
                    break;
                case '+':
                    add_token(ts, TOKEN_PLUS, "+");
                    break;
                case '-':
                    add_token(ts, TOKEN_MINUS, "-");
                    break;
                case '*':
                    add_token(ts, TOKEN_STAR, "*");
                    break;
                case '/':
                    add_token(ts, TOKEN_SLASH, "/");
                    break;
                case '(':
                    add_token(ts, TOKEN_LPAREN, "(");
                    break;
                case ')':
                    add_token(ts, TOKEN_RPAREN, ")");
                    break;
                default:
                    fprintf(stderr, "Unknown character: %c\n", input[i]);
                    break;
            }
        }
    }
    add_token(ts, TOKEN_EOF, "");
}

void print_tokens(const TokenStream* ts) {
    for (int i = 0; i < ts->total; i++) {
        Token token = ts->tokens[i];
        printf("Token %d: Type=%d, Value='%s'\n", i, token.type, token.value);
    }
}

int main() {
    char input[MAX_INPUT_LENGTH];
    TokenStream ts;
    
    init_token_stream(&ts);
    
    printf("Enter a line of C code: ");
    if (fgets(input, MAX_INPUT_LENGTH, stdin) == NULL) {
        fprintf(stderr, "Error reading input.\n");
        return EXIT_FAILURE;
    }
    
    parse_input(input, &ts);
    
    printf("Parsed Tokens:\n");
    print_tokens(&ts);
    
    return EXIT_SUCCESS;
}