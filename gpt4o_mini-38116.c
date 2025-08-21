//GPT-4o-mini DATASET v1.0 Category: Syntax parsing ; Style: peaceful
#include <stdio.h>
#include <stdlib.h>
#include <ctype.h>

typedef struct {
    const char *expression;
    int pos;
    char current_char;
} Parser;

void parse_error() {
    fprintf(stderr, "Error parsing the expression.\n");
    exit(EXIT_FAILURE);
}

void advance(Parser *parser) {
    parser->pos++;
    if (parser->pos > strlen(parser->expression) - 1) {
        parser->current_char = '\0'; // End of input
    } else {
        parser->current_char = parser->expression[parser->pos];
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

int parse_factor(Parser *parser);

int parse_term(Parser *parser) {
    int result = parse_factor(parser);
    while (parser->current_char == '*' || parser->current_char == '/') {
        char op = parser->current_char;
        advance(parser);
        int rhs = parse_factor(parser);
        if (op == '*') {
            result *= rhs;
        } else {
            result /= rhs;
        }
    }
    return result;
}

int parse_factor(Parser *parser) {
    if (isdigit(parser->current_char)) {
        return parse_integer(parser);
    } else if (parser->current_char == '(') {
        advance(parser);
        int result = parse_term(parser);
        if (parser->current_char != ')') {
            parse_error();
        }
        advance(parser);
        return result;
    }
    parse_error();
    return 0; // Unreachable, but avoids warnings
}

int parse_expression(Parser *parser) {
    int result = parse_term(parser);
    while (parser->current_char == '+' || parser->current_char == '-') {
        char op = parser->current_char;
        advance(parser);
        int rhs = parse_term(parser);
        if (op == '+') {
            result += rhs;
        } else {
            result -= rhs;
        }
    }
    return result;
}

int evaluate(const char *expression) {
    Parser parser = {expression, 0, expression[0]};
    int result = parse_expression(&parser);
    if (parser.current_char != '\0') {
        parse_error();
    }
    return result;
}

int main() {
    printf("Welcome to the peaceful arithmetic expression parser!\n");
    printf("Please enter an arithmetic expression to evaluate:\n");
    
    char expression[256];
    fgets(expression, sizeof(expression), stdin);
    
    int result = evaluate(expression);
    printf("The result of the expression is: %d\n", result);
    
    return 0;
}