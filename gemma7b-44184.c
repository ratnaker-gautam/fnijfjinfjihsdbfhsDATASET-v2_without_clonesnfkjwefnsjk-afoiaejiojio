//Gemma-7B DATASET v1.0 Category: Building a XML Parser ; Style: rigorous
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_BUFFER_SIZE 1024

typedef struct Node {
    char* data;
    struct Node* next;
} Node;

typedef struct XMLParser {
    Node* head;
    char* currentElement;
    char* currentValue;
} XMLParser;

XMLParser* parser_init() {
    XMLParser* parser = malloc(sizeof(XMLParser));
    parser->head = NULL;
    parser->currentElement = NULL;
    parser->currentValue = NULL;
    return parser;
}

void parser_parse(XMLParser* parser, char* xmlData) {
    char* buffer = malloc(MAX_BUFFER_SIZE);
    char* start = xmlData;
    int i = 0;

    while (*start) {
        buffer[i++] = *start;
        start++;

        if (i == MAX_BUFFER_SIZE - 1) {
            buffer[i] = '\0';
            parser_process(parser, buffer);
            i = 0;
        }
    }

    free(buffer);
}

void parser_process(XMLParser* parser, char* data) {
    Node* newNode = malloc(sizeof(Node));
    newNode->data = strdup(data);
    newNode->next = parser->head;
    parser->head = newNode;

    if (strcmp(parser->currentElement, "element") == 0) {
        parser->currentValue = data;
    }
}

int main() {
    XMLParser* parser = parser_init();
    parser_parse(parser, "<element>This is an element</element>");

    Node* node = parser->head;
    while (node) {
        printf("%s\n", node->data);
        node = node->next;
    }

    printf("Current element: %s\n", parser->currentValue);

    return 0;
}