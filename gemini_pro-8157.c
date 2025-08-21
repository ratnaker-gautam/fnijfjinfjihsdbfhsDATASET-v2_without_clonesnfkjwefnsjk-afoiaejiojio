//GEMINI-pro DATASET v1.0 Category: Syntax parsing ; Style: Linus Torvalds
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_LINE_LENGTH 1024
#define MAX_TOKEN_LENGTH 64

enum token_type {
    TOKEN_INVALID,
    TOKEN_IDENTIFIER,
    TOKEN_KEYWORD,
    TOKEN_OPERATOR,
    TOKEN_PUNCTUATOR,
    TOKEN_LITERAL
};

struct token {
    enum token_type type;
    char *value;
};

struct parser {
    char *input;
    int input_length;
    int input_index;
    struct token current_token;
};

struct parser *parser_create(char *input)
{
    struct parser *parser = malloc(sizeof(struct parser));
    if (!parser) {
        return NULL;
    }

    parser->input = input;
    parser->input_length = strlen(input);
    parser->input_index = 0;
    parser->current_token.type = TOKEN_INVALID;
    parser->current_token.value = NULL;

    return parser;
}

void parser_destroy(struct parser *parser)
{
    if (!parser) {
        return;
    }

    if (parser->current_token.value) {
        free(parser->current_token.value);
    }

    free(parser);
}

int parser_next_token(struct parser *parser)
{
    while (parser->input_index < parser->input_length) {
        char c = parser->input[parser->input_index];

        if (isspace(c)) {
            parser->input_index++;
            continue;
        }

        if (isalpha(c)) {
            parser->current_token.type = TOKEN_IDENTIFIER;
            parser->current_token.value = malloc(MAX_TOKEN_LENGTH);
            if (!parser->current_token.value) {
                return -1;
            }

            int i = 0;
            while (parser->input_index < parser->input_length &&
                   (isalpha(parser->input[parser->input_index]) ||
                    isdigit(parser->input[parser->input_index]) ||
                    parser->input[parser->input_index] == '_')) {
                parser->current_token.value[i++] = parser->input[parser->input_index++];
            }

            parser->current_token.value[i] = '\0';

            return 0;
        }

        if (isdigit(c)) {
            parser->current_token.type = TOKEN_LITERAL;
            parser->current_token.value = malloc(MAX_TOKEN_LENGTH);
            if (!parser->current_token.value) {
                return -1;
            }

            int i = 0;
            while (parser->input_index < parser->input_length &&
                   isdigit(parser->input[parser->input_index])) {
                parser->current_token.value[i++] = parser->input[parser->input_index++];
            }

            parser->current_token.value[i] = '\0';

            return 0;
        }

        if (strchr("+-*/%=", c)) {
            parser->current_token.type = TOKEN_OPERATOR;
            parser->current_token.value = malloc(2);
            if (!parser->current_token.value) {
                return -1;
            }

            parser->current_token.value[0] = c;
            parser->current_token.value[1] = '\0';

            parser->input_index++;

            return 0;
        }

        if (strchr("(){};,", c)) {
            parser->current_token.type = TOKEN_PUNCTUATOR;
            parser->current_token.value = malloc(2);
            if (!parser->current_token.value) {
                return -1;
            }

            parser->current_token.value[0] = c;
            parser->current_token.value[1] = '\0';

            parser->input_index++;

            return 0;
        }

        parser->current_token.type = TOKEN_INVALID;
        parser->input_index++;
    }

    return 1;
}

int main(void)
{
    char *input = "int main() {\n\
        int a = 10;\n\
        return 0;\n\
    }";

    struct parser *parser = parser_create(input);
    if (!parser) {
        return EXIT_FAILURE;
    }

    while (parser_next_token(parser) == 0) {
        switch (parser->current_token.type) {
        case TOKEN_INVALID:
            printf("Invalid token\n");
            break;
        case TOKEN_IDENTIFIER:
            printf("Identifier: %s\n", parser->current_token.value);
            break;
        case TOKEN_KEYWORD:
            printf("Keyword: %s\n", parser->current_token.value);
            break;
        case TOKEN_OPERATOR:
            printf("Operator: %s\n", parser->current_token.value);
            break;
        case TOKEN_PUNCTUATOR:
            printf("Punctuator: %s\n", parser->current_token.value);
            break;
        case TOKEN_LITERAL:
            printf("Literal: %s\n", parser->current_token.value);
            break;
        }

        if (parser->current_token.value) {
            free(parser->current_token.value);
            parser->current_token.value = NULL;
        }
    }

    parser_destroy(parser);

    return EXIT_SUCCESS;
}