//Gemma-7B DATASET v1.0 Category: Building a XML Parser ; Style: creative
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_BUFFER_SIZE 1024

typedef struct Node {
    char *data;
    struct Node *next;
} Node;

typedef struct XMLParser {
    Node *head;
    char **buffer;
    int bufferSize;
    int position;
} XMLParser;

XMLParser *parser_init() {
    XMLParser *parser = (XMLParser *)malloc(sizeof(XMLParser));
    parser->head = NULL;
    parser->buffer = NULL;
    parser->bufferSize = 0;
    parser->position = 0;

    return parser;
}

void parser_parse(XMLParser *parser, char *xml_data) {
    int i = 0;
    char *token = NULL;

    parser->bufferSize = MAX_BUFFER_SIZE;
    parser->buffer = (char **)malloc(parser->bufferSize * sizeof(char *));

    parser->position = 0;

    for (i = 0; xml_data[i] != '\0'; i++) {
        if (token == NULL) {
            token = (char *)malloc(MAX_BUFFER_SIZE);
        }

        if (xml_data[i] == '<') {
            parser_add_node(parser, token);
            token = NULL;
        } else if (xml_data[i] == '>') {
            token = NULL;
        } else {
            token[parser->position++] = xml_data[i];
        }
    }

    parser_add_node(parser, token);

    free(parser->buffer);
}

void parser_add_node(XMLParser *parser, char *data) {
    Node *newNode = (Node *)malloc(sizeof(Node));
    newNode->data = data;
    newNode->next = parser->head;
    parser->head = newNode;
}

void parser_print_nodes(XMLParser *parser) {
    Node *node = parser->head;

    while (node) {
        printf("%s ", node->data);
        node = node->next;
    }

    printf("\n");
}

int main() {
    XMLParser *parser = parser_init();
    char *xml_data = "<foo><bar>Hello, world!</bar></foo>";
    parser_parse(parser, xml_data);
    parser_print_nodes(parser);

    return 0;
}