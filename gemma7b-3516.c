//Gemma-7B DATASET v1.0 Category: Syntax parsing ; Style: careful
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_IDENTIFIER_LENGTH 255

typedef struct Token {
    char type;
    char identifier[MAX_IDENTIFIER_LENGTH];
    int value;
} Token;

typedef struct Parser {
    Token **tokens;
    int token_count;
    char **source_code;
    int source_code_length;
} Parser;

Parser *parser_init(char **source_code, int source_code_length) {
    Parser *parser = malloc(sizeof(Parser));

    parser->tokens = NULL;
    parser->token_count = 0;
    parser->source_code = source_code;
    parser->source_code_length = source_code_length;

    return parser;
}

void parser_lex(Parser *parser) {
    char *source_code = parser->source_code;
    int source_code_length = parser->source_code_length;

    for (int i = 0; i < source_code_length; i++) {
        char current_char = source_code[i];

        switch (current_char) {
            case '(':
            case ')':
            case '{':
            case '}':
            case ',':
            case ';':
            case ':':
            case '"':
                parser_add_token(parser, current_char);
                break;

            default:
                if (isalpha(current_char)) {
                    parser_add_token(parser, current_char);
                } else if (isdigit(current_char)) {
                    parser_add_token(parser, current_char);
                }
                break;
        }
    }
}

void parser_add_token(Parser *parser, char token_type, char *identifier, int value) {
    Token *token = malloc(sizeof(Token));

    token->type = token_type;
    strcpy(token->identifier, identifier);
    token->value = value;

    parser->tokens = realloc(parser->tokens, (parser->token_count + 1) * sizeof(Token));
    parser->tokens[parser->token_count++] = token;
}

int main() {
    char *source_code = "int main() { return 0; }";
    int source_code_length = strlen(source_code);

    Parser *parser = parser_init(source_code, source_code_length);
    parser_lex(parser);

    for (int i = 0; i < parser->token_count; i++) {
        Token *token = parser->tokens[i];
        printf("Type: %c, Identifier: %s, Value: %d\n", token->type, token->identifier, token->value);
    }

    return 0;
}