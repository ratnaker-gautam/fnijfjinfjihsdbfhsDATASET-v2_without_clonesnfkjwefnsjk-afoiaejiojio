//GPT-4o-mini DATASET v1.0 Category: Syntax parsing ; Style: thoughtful
#include <stdio.h>
#include <stdlib.h>
#include <ctype.h>
#include <string.h>

#define MAX_LEN 100

typedef enum {
    TOKEN_NUMBER,
    TOKEN_PLUS,
    TOKEN_MINUS,
    TOKEN_MULTIPLY,
    TOKEN_DIVIDE,
    TOKEN_LPAREN,
    TOKEN_RPAREN,
    TOKEN_END,
    TOKEN_INVALID
} TokenType;

typedef struct {
    TokenType type;
    int value;
} Token;

typedef struct {
    const char *input;
    size_t position;
    Token current_token;
} Parser;

void error(const char *message) {
    fprintf(stderr, "Error: %s\n", message);
    exit(EXIT_FAILURE);
}

void init_parser(Parser *parser, const char *input) {
    parser->input = input;
    parser->position = 0;
    parser->current_token.type = TOKEN_INVALID; // Initialize token
}

Token next_token(Parser *parser) {
    while (parser->position < strlen(parser->input) && isspace(parser->input[parser->position])) {
        parser->position++;
    }

    if (parser->position >= strlen(parser->input)) {
        return (Token){TOKEN_END, 0};
    }

    char current_char = parser->input[parser->position];

    if (isdigit(current_char)) {
        int value = 0;
        while (parser->position < strlen(parser->input) && isdigit(parser->input[parser->position])) {
            value = value * 10 + (parser->input[parser->position] - '0');
            parser->position++;
        }
        return (Token){TOKEN_NUMBER, value};
    }

    if (current_char == '+') {
        parser->position++;
        return (Token){TOKEN_PLUS, 0};
    }
    if (current_char == '-') {
        parser->position++;
        return (Token){TOKEN_MINUS, 0};
    }
    if (current_char == '*') {
        parser->position++;
        return (Token){TOKEN_MULTIPLY, 0};
    }
    if (current_char == '/') {
        parser->position++;
        return (Token){TOKEN_DIVIDE, 0};
    }
    if (current_char == '(') {
        parser->position++;
        return (Token){TOKEN_LPAREN, 0};
    }
    if (current_char == ')') {
        parser->position++;
        return (Token){TOKEN_RPAREN, 0};
    }

    return (Token){TOKEN_INVALID, 0};
}

void consume(Parser *parser, TokenType type) {
    if (parser->current_token.type == type) {
        parser->current_token = next_token(parser);
    } else {
        error("Unexpected token");
    }
}

int factor(Parser *parser) {
    int result;

    if (parser->current_token.type == TOKEN_NUMBER) {
        result = parser->current_token.value;
        consume(parser, TOKEN_NUMBER);
    } else if (parser->current_token.type == TOKEN_LPAREN) {
        consume(parser, TOKEN_LPAREN);
        result = expression(parser);
        consume(parser, TOKEN_RPAREN);
    } else {
        error("Invalid factor");
    }

    return result;
}

int term(Parser *parser) {
    int result = factor(parser);

    while (parser->current_token.type == TOKEN_MULTIPLY || parser->current_token.type == TOKEN_DIVIDE) {
        if (parser->current_token.type == TOKEN_MULTIPLY) {
            consume(parser, TOKEN_MULTIPLY);
            result *= factor(parser);
        } else if (parser->current_token.type == TOKEN_DIVIDE) {
            consume(parser, TOKEN_DIVIDE);
            int divisor = factor(parser);
            if (divisor == 0) {
                error("Division by zero");
            }
            result /= divisor;
        }
    }

    return result;
}

int expression(Parser *parser) {
    int result = term(parser);

    while (parser->current_token.type == TOKEN_PLUS || parser->current_token.type == TOKEN_MINUS) {
        if (parser->current_token.type == TOKEN_PLUS) {
            consume(parser, TOKEN_PLUS);
            result += term(parser);
        } else if (parser->current_token.type == TOKEN_MINUS) {
            consume(parser, TOKEN_MINUS);
            result -= term(parser);
        }
    }

    return result;
}

int evaluate(const char *input) {
    Parser parser;
    init_parser(&parser, input);
    parser.current_token = next_token(&parser);
    int result = expression(&parser);
    if (parser.current_token.type != TOKEN_END) {
        error("Extra tokens after expression");
    }
    return result;
}

int main() {
    char input[MAX_LEN];

    printf("Enter an expression to evaluate (or 'exit' to quit):\n");
    
    while (1) {
        printf("> ");
        fgets(input, MAX_LEN, stdin);
        input[strcspn(input, "\n")] = 0; // Remove the newline character

        if (strcmp(input, "exit") == 0) {
            break;
        }

        int result = evaluate(input);
        printf("Result: %d\n", result);
    }

    return 0;
}