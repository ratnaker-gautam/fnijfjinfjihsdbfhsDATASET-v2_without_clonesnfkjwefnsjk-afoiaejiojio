//Gemma-7B DATASET v1.0 Category: Building a JSON Parser ; Style: genius
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_BUFFER_SIZE 1024

typedef struct Node {
    char *key;
    struct Node *next;
    void *data;
} Node;

typedef struct JsonParser {
    Node *head;
    char *buffer;
    int bufferSize;
    int position;
} JsonParser;

JsonParser *jsonStringParser(int size) {
    JsonParser *parser = (JsonParser *)malloc(sizeof(JsonParser));
    parser->head = NULL;
    parser->buffer = (char *)malloc(size);
    parser->bufferSize = size;
    parser->position = 0;
    return parser;
}

void parseJsonString(JsonParser *parser, char *jsonString) {
    parser->buffer = jsonString;
    parser->position = 0;
    parseJsonItem(parser);
}

void parseJsonItem(JsonParser *parser) {
    char currentChar;
    Node *newNode;
    switch (currentChar = parser->buffer[parser->position]) {
        case '"':
            newNode = (Node *)malloc(sizeof(Node));
            newNode->key = parser->buffer + parser->position + 1;
            newNode->next = parser->head;
            parser->head = newNode;
            parser->position++;
            break;
        case ':':
            newNode = (Node *)malloc(sizeof(Node));
            newNode->key = NULL;
            newNode->next = parser->head;
            parser->head = newNode;
            parser->position++;
            break;
        case ',':
            newNode = (Node *)malloc(sizeof(Node));
            newNode->key = NULL;
            newNode->next = parser->head;
            parser->head = newNode;
            parser->position++;
            break;
        case 'N':
            parser->position++;
            break;
        default:
            parser->position++;
            break;
    }
}

int main() {
    JsonParser *parser = jsonStringParser(MAX_BUFFER_SIZE);
    parseJsonString(parser, "\"name\": \"John Doe\", \"age\": 30");
    Node *node = parser->head;
    while (node) {
        printf("%s: %s\n", node->key, node->data);
        node = node->next;
    }
    return 0;
}