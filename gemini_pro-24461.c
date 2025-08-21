//GEMINI-pro DATASET v1.0 Category: Syntax parsing ; Style: realistic
#include <stdlib.h>
#include <stdio.h>
#include <string.h>

#define MAX_LINE_LENGTH 1024
#define MAX_TOKEN_LENGTH 128

enum Token_Type {
    TOKEN_EOF,
    TOKEN_NUMBER,
    TOKEN_IDENTIFIER,
    TOKEN_KEYWORD,
    TOKEN_OPERATOR,
    TOKEN_PUNCTUATOR
};

struct Token {
    enum Token_Type type;
    char *value;
};

struct Parser {
    char *input;
    int position;
    struct Token current_token;
};

void init_parser(struct Parser *parser, char *input) {
    parser->input = input;
    parser->position = 0;
    parser->current_token.type = TOKEN_EOF;
    parser->current_token.value = NULL;
}

void destroy_parser(struct Parser *parser) {
    if (parser->current_token.value != NULL) {
        free(parser->current_token.value);
    }
}

struct Token get_next_token(struct Parser *parser) {
    if (parser->position >= strlen(parser->input)) {
        return parser->current_token;
    }

    parser->current_token.type = TOKEN_EOF;
    parser->current_token.value = NULL;

    while (parser->position < strlen(parser->input) && isspace(parser->input[parser->position])) {
        parser->position++;
    }

    if (parser->position >= strlen(parser->input)) {
        return parser->current_token;
    }

    if (isdigit(parser->input[parser->position])) {
        parser->current_token.type = TOKEN_NUMBER;
        parser->current_token.value = malloc(MAX_TOKEN_LENGTH + 1);
        int i = 0;
        while (parser->position < strlen(parser->input) && isdigit(parser->input[parser->position])) {
            parser->current_token.value[i++] = parser->input[parser->position++];
        }
        parser->current_token.value[i] = '\0';
    } else if (isalpha(parser->input[parser->position])) {
        parser->current_token.type = TOKEN_IDENTIFIER;
        parser->current_token.value = malloc(MAX_TOKEN_LENGTH + 1);
        int i = 0;
        while (parser->position < strlen(parser->input) && isalnum(parser->input[parser->position])) {
            parser->current_token.value[i++] = parser->input[parser->position++];
        }
        parser->current_token.value[i] = '\0';
    } else if (strchr("+-*/", parser->input[parser->position])) {
        parser->current_token.type = TOKEN_OPERATOR;
        parser->current_token.value = malloc(2);
        parser->current_token.value[0] = parser->input[parser->position++];
        parser->current_token.value[1] = '\0';
    } else if (strchr("();,", parser->input[parser->position])) {
        parser->current_token.type = TOKEN_PUNCTUATOR;
        parser->current_token.value = malloc(2);
        parser->current_token.value[0] = parser->input[parser->position++];
        parser->current_token.value[1] = '\0';
    }

    return parser->current_token;
}

int main() {
    char input[] = "1 + 2 * 3";
    struct Parser parser;
    init_parser(&parser, input);

    while (parser.current_token.type != TOKEN_EOF) {
        struct Token token = get_next_token(&parser);
        printf("Token %s (%d)\n", token.value, token.type);
    }

    destroy_parser(&parser);
    return 0;
}