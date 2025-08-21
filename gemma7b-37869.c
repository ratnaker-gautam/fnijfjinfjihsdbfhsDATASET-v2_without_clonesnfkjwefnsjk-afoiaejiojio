//Gemma-7B DATASET v1.0 Category: Building a JSON Parser ; Style: multivariable
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_BUFFER_SIZE 1024

typedef struct Node {
    char* data;
    struct Node* next;
} Node;

typedef struct JSONParser {
    Node* head;
    char* buffer;
    int bufferSize;
    int position;
} JSONParser;

JSONParser* parser_init(int size) {
    JSONParser* parser = malloc(sizeof(JSONParser));
    parser->head = NULL;
    parser->buffer = NULL;
    parser->bufferSize = size;
    parser->position = 0;

    return parser;
}

void parser_parse(JSONParser* parser, char* jsonStr) {
    parser->buffer = realloc(parser->buffer, parser->bufferSize * 2);
    parser->bufferSize *= 2;

    parser->position = 0;
    parser->head = NULL;

    while (*jsonStr) {
        switch (*jsonStr) {
            case '"':
                parser_add_string(parser, jsonStr);
                break;
            case '{' :
                parser_add_object(parser, jsonStr);
                break;
            case '[' :
                parser_add_array(parser, jsonStr);
                break;
            default:
                parser_add_other(parser, jsonStr);
                break;
        }

        jsonStr++;
    }
}

void parser_add_string(JSONParser* parser, char* str) {
    Node* newNode = malloc(sizeof(Node));
    newNode->data = strdup(str);
    newNode->next = parser->head;
    parser->head = newNode;
}

void parser_add_object(JSONParser* parser, char* str) {
    parser_add_string(parser, str);
}

void parser_add_array(JSONParser* parser, char* str) {
    parser_add_string(parser, str);
}

void parser_add_other(JSONParser* parser, char* str) {
    parser_add_string(parser, str);
}

int main() {
    JSONParser* parser = parser_init(MAX_BUFFER_SIZE);
    parser_parse(parser, "{ 'name': 'John Doe', 'age': 30 }");

    Node* node = parser->head;
    while (node) {
        printf("%s\n", node->data);
        node = node->next;
    }

    return 0;
}