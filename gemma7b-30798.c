//Gemma-7B DATASET v1.0 Category: Syntax parsing ; Style: visionary
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

typedef struct Node {
    char data;
    struct Node* next;
} Node;

typedef struct Parser {
    char* source;
    int position;
    Node* head;
} Parser;

Parser* parser_init(char* source) {
    Parser* parser = malloc(sizeof(Parser));
    parser->source = strdup(source);
    parser->position = 0;
    parser->head = NULL;
    return parser;
}

void parser_parse(Parser* parser) {
    char token;
    while ((token = parser->source[parser->position]) != '\0') {
        switch (token) {
            case '(':
                parser_insert_node(parser, token);
                break;
            case ')':
                parser_insert_node(parser, token);
                break;
            case ',':
                parser_insert_node(parser, token);
                break;
            default:
                parser_insert_node(parser, token);
                break;
        }
        parser->position++;
    }
}

void parser_insert_node(Parser* parser, char token) {
    Node* node = malloc(sizeof(Node));
    node->data = token;
    node->next = NULL;

    if (parser->head == NULL) {
        parser->head = node;
    } else {
        parser->head->next = node;
        parser->head = node;
    }
}

void parser_print(Parser* parser) {
    Node* node = parser->head;
    while (node) {
        printf("%c ", node->data);
        node = node->next;
    }
    printf("\n");
}

int main() {
    char* source = "((a),b),c)";
    Parser* parser = parser_init(source);
    parser_parse(parser);
    parser_print(parser);
    return 0;
}