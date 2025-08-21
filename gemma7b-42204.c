//Gemma-7B DATASET v1.0 Category: Building a XML Parser ; Style: single-threaded
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_BUFFER_SIZE 1024

struct Node {
    char *data;
    struct Node *next;
};

struct XMLParser {
    struct Node *head;
    int currentPosition;
    char buffer[MAX_BUFFER_SIZE];
    char *currentElement;
    int elementDepth;
};

void parseXML(struct XMLParser *parser, char *xmlData) {
    parser->currentPosition = 0;
    parser->head = NULL;
    parser->currentElement = NULL;
    parser->elementDepth = 0;

    while (*xmlData) {
        switch (*xmlData) {
            case '<':
                parser->currentElement = xmlData + 1;
                parser->elementDepth++;
                break;
            case '>':
                parser->currentElement = NULL;
                parser->elementDepth--;
                break;
            case ' ':
                if (parser->currentElement) {
                    struct Node *newNode = malloc(sizeof(struct Node));
                    newNode->data = strdup(parser->currentElement);
                    newNode->next = parser->head;
                    parser->head = newNode;
                }
                break;
            default:
                parser->buffer[parser->currentPosition++] = *xmlData;
                break;
        }

        xmlData++;
    }

    parser->buffer[parser->currentPosition] = '\0';
}

int main() {
    struct XMLParser parser;
    char xmlData[] = "<foo><bar>baz</bar></foo>";

    parseXML(&parser, xmlData);

    struct Node *node = parser.head;
    while (node) {
        printf("%s\n", node->data);
        node = node->next;
    }

    return 0;
}