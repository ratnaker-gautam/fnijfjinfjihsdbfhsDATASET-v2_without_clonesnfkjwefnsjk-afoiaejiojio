//Gemma-7B DATASET v1.0 Category: Building a XML Parser ; Style: surrealist
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

typedef struct Node {
    char data;
    struct Node* next;
} Node;

typedef struct Parser {
    Node* head;
    int state;
    char buffer[1024];
} Parser;

Parser* parser_init() {
    Parser* parser = malloc(sizeof(Parser));
    parser->head = NULL;
    parser->state = 0;
    parser->buffer[0] = '\0';
    return parser;
}

void parser_parse(Parser* parser, char data) {
    switch (parser->state) {
        case 0:
            if (data == '<') {
                parser->state = 1;
            } else {
                parser->buffer[parser->buffer[0]++] = data;
            }
            break;
        case 1:
            if (data == '>') {
                parser->state = 2;
                parser->buffer[parser->buffer[0]++] = '\0';
                node_add(parser->head, parser->buffer);
            } else {
                parser->buffer[parser->buffer[0]++] = data;
            }
            break;
        case 2:
            parser->buffer[parser->buffer[0]++] = data;
            if (data == ' ') {
                parser->state = 0;
            }
            break;
    }
}

void node_add(Node* head, char* data) {
    Node* node = malloc(sizeof(Node));
    node->data = data[0];
    node->next = head;
    head = node;
}

int main() {
    Parser* parser = parser_init();
    parser_parse(parser, '<');
    parser_parse(parser, 'a');
    parser_parse(parser, 'b');
    parser_parse(parser, 'c');
    parser_parse(parser, '>');
    parser_parse(parser, ' ');
    parser_parse(parser, 'D');
    parser_parse(parser, 'E');
    parser_parse(parser, '>');

    return 0;
}