//Gemma-7B DATASET v1.0 Category: Building a JSON Parser ; Style: thoughtful
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_BUFFER_SIZE 1024

typedef struct Node {
    char data[MAX_BUFFER_SIZE];
    struct Node* next;
} Node;

typedef struct JSONParser {
    Node* head;
    int currentPosition;
    char buffer[MAX_BUFFER_SIZE];
} JSONParser;

JSONParser* parser_init() {
    JSONParser* parser = malloc(sizeof(JSONParser));
    parser->head = NULL;
    parser->currentPosition = 0;
    parser->buffer[0] = '\0';
    return parser;
}

void parser_parse(JSONParser* parser, char data) {
    switch (data) {
        case '"':
            parser->buffer[parser->currentPosition++] = '"';
            break;
        case ' ':
            parser->buffer[parser->currentPosition++] = '\0';
            node_add(parser);
            break;
        default:
            parser->buffer[parser->currentPosition++] = data;
            break;
    }
}

void node_add(JSONParser* parser) {
    Node* node = malloc(sizeof(Node));
    node->next = parser->head;
    parser->head = node;
}

void parser_finalize(JSONParser* parser) {
    free(parser);
}

int main() {
    JSONParser* parser = parser_init();
    parser_parse(parser, '"hello, world"');
    parser_parse(parser, ' ');
    parser_parse(parser, '"another string"');
    parser_finalize(parser);

    return 0;
}