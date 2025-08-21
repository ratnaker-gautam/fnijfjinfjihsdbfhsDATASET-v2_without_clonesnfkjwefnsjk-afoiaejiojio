//Gemma-7B DATASET v1.0 Category: Building a JSON Parser ; Style: peaceful
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_BUFFER_SIZE 1024

typedef struct Node {
    char *key;
    struct Node *next;
    void *value;
} Node;

typedef struct JsonParser {
    Node *head;
    char **buffer;
    int bufferSize;
    int position;
} JsonParser;

JsonParser *parser_init(int size) {
    JsonParser *parser = malloc(sizeof(JsonParser));
    parser->head = NULL;
    parser->buffer = NULL;
    parser->bufferSize = size;
    parser->position = 0;

    return parser;
}

void parser_parse(JsonParser *parser, char *jsonStr) {
    parser->buffer = realloc(parser->buffer, parser->bufferSize * 2);
    parser->bufferSize *= 2;
    parser->position = 0;

    char *p = jsonStr;
    while (*p) {
        switch (*p) {
            case '"':
                parser_addKey(parser, p);
                break;
            case ':':
                parser_addValue(parser, p);
                break;
            case ',':
                parser_addComma(parser);
                break;
            default:
                parser_advance(parser);
                break;
        }

        p++;
    }

    parser_finalize(parser);
}

void parser_addKey(JsonParser *parser, char *key) {
    Node *newNode = malloc(sizeof(Node));
    newNode->key = strdup(key);
    newNode->next = parser->head;
    parser->head = newNode;
}

void parser_addValue(JsonParser *parser, char *value) {
    parser_addComma(parser);
    parser_addKey(parser, value);
}

void parser_addComma(JsonParser *parser) {
    Node *newNode = malloc(sizeof(Node));
    newNode->key = strdup(", ");
    newNode->next = parser->head;
    parser->head = newNode;
}

void parser_advance(JsonParser *parser) {
    parser->position++;
}

void parser_finalize(JsonParser *parser) {
    free(parser->buffer);
    free(parser->head);
    free(parser);
}

int main() {
    JsonParser *parser = parser_init(MAX_BUFFER_SIZE);
    parser_parse(parser, "{ 'name': 'John Doe', 'age': 30 }");

    Node *node = parser->head;
    while (node) {
        printf("%s: %s\n", node->key, (char *)node->value);
        node = node->next;
    }

    parser_finalize(parser);

    return 0;
}