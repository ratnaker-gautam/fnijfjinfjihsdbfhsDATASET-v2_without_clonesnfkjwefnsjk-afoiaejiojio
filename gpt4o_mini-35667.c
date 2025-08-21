//GPT-4o-mini DATASET v1.0 Category: Syntax parsing ; Style: sophisticated
#include <stdio.h>
#include <stdlib.h>
#include <ctype.h>

typedef struct {
    const char *input;
    int pos;
    char current_char;
} Parser;

void advance(Parser *parser) {
    parser->pos++;
    if (parser->pos > strlen(parser->input) - 1) {
        parser->current_char = '\0'; // Indicates end of input
    } else {
        parser->current_char = parser->input[parser->pos];
    }
}

void skip_whitespace(Parser *parser) {
    while (parser->current_char != '\0' && isspace(parser->current_char)) {
        advance(parser);
    }
}

int parse_integer(Parser *parser) {
    int result = 0;
    while (parser->current_char != '\0' && isdigit(parser->current_char)) {
        result = result * 10 + (parser->current_char - '0');
        advance(parser);
    }
    return result;
}

int factor(Parser *parser);

int term(Parser *parser) {
    int result = factor(parser);
    while (parser->current_char == '*' || parser->current_char == '/') {
        char operator = parser->current_char;
        advance(parser);
        int next_factor = factor(parser);
        if (operator == '*') {
            result *= next_factor;
        } else {
            if (next_factor == 0) {
                fprintf(stderr, "Error: Division by zero.\n");
                exit(EXIT_FAILURE);
            }
            result /= next_factor;
        }
    }
    return result;
}

int factor(Parser *parser) {
    int result;
    if (parser->current_char == '(') {
        advance(parser);
        result = term(parser);
        advance(parser); // Skip ')'
    } else if (isdigit(parser->current_char)) {
        result = parse_integer(parser);
    } else {
        fprintf(stderr, "Error: Unexpected character '%c'\n", parser->current_char);
        exit(EXIT_FAILURE);
    }
    return result;
}

int expr(Parser *parser) {
    int result = term(parser);
    while (parser->current_char == '+' || parser->current_char == '-') {
        char operator = parser->current_char;
        advance(parser);
        int next_term = term(parser);
        if (operator == '+') {
            result += next_term;
        } else {
            result -= next_term;
        }
    }
    return result;
}

int parse(const char *input) {
    Parser parser = {input, 0, input[0]};
    return expr(&parser);
}

int main() {
    char input[256];
    printf("Enter a mathematical expression: ");
    fgets(input, sizeof(input), stdin);
  
    // Remove newline character
    size_t len = strlen(input);
    if (len > 0 && input[len - 1] == '\n') {
        input[len - 1] = '\0';
    }

    int result = parse(input);
    printf("Result: %d\n", result);
    return 0;
}