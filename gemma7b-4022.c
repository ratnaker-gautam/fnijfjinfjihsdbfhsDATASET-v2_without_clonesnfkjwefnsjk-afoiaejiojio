//Gemma-7B DATASET v1.0 Category: Building a JSON Parser ; Style: unmistakable
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_BUFFER_SIZE 256

typedef struct JSONParser {
    char **buffer;
    int size;
    int pos;
    int depth;
} JSONParser;

JSONParser *parser_init(int size) {
    JSONParser *parser = malloc(sizeof(JSONParser));
    parser->buffer = malloc(size * MAX_BUFFER_SIZE);
    parser->size = size;
    parser->pos = 0;
    parser->depth = 0;
    return parser;
}

void parser_free(JSONParser *parser) {
    free(parser->buffer);
    free(parser);
}

void parser_add_char(JSONParser *parser, char c) {
    if (parser->pos >= parser->size) {
        parser->buffer = realloc(parser->buffer, (parser->size + 1) * MAX_BUFFER_SIZE);
        parser->size++;
    }
    parser->buffer[parser->pos++] = c;
}

void parser_inc_depth(JSONParser *parser) {
    parser->depth++;
}

void parser_dec_depth(JSONParser *parser) {
    parser->depth--;
}

JSONParser *parser_parse(char *json_str) {
    JSONParser *parser = parser_init(strlen(json_str) + 1);
    char *str = strdup(json_str);
    char c;
    while ((c = *str++) != '\0') {
        switch (c) {
            case '"':
                parser_add_char(parser, '"');
                break;
            case ':':
                parser_add_char(parser, ':');
                parser_inc_depth(parser);
                break;
            case '}':
                parser_add_char(parser, '}');
                parser_dec_depth(parser);
                break;
            case ',':
                parser_add_char(parser, ',');
                break;
            default:
                parser_add_char(parser, c);
        }
    }
    parser_add_char(parser, '\0');
    parser_free(parser);
    return parser;
}

int main() {
    char *json_str = "{ 'name': 'John Doe', 'age': 30 }";
    JSONParser *parser = parser_parse(json_str);
    printf("Name: %s\n", parser->buffer[parser->pos - 2]);
    printf("Age: %d\n", parser->buffer[parser->pos - 1]);
    parser_free(parser);
    return 0;
}