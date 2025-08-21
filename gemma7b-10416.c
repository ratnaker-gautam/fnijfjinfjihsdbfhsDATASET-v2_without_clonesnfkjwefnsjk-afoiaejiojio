//Gemma-7B DATASET v1.0 Category: Building a XML Parser ; Style: visionary
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_BUFFER_SIZE 1024

typedef struct Node {
    char *data;
    struct Node *next;
} Node;

struct Parser {
    Node *head;
    char *buffer;
    int position;
    int bufferSize;
    int state;
};

void initializeParser(struct Parser *parser) {
    parser->head = NULL;
    parser->buffer = NULL;
    parser->position = 0;
    parser->bufferSize = MAX_BUFFER_SIZE;
    parser->state = 0;
}

void parseXML(struct Parser *parser) {
    parser->buffer = malloc(parser->bufferSize);
    parser->buffer[0] = '\0';

    while (1) {
        int character = fgetc(stdin);

        switch (parser->state) {
            case 0:
                if (character == '<') {
                    parser->state = 1;
                } else if (character == EOF) {
                    printf("Error: Unexpected end of file.\n");
                    exit(1);
                } else {
                    parser->buffer[parser->position++] = character;
                }
                break;

            case 1:
                if (character == '>') {
                    parser->buffer[parser->position++] = '\0';
                    parser->state = 2;
                } else if (character == EOF) {
                    printf("Error: Missing closing parenthesis.\n");
                    exit(1);
                } else {
                    parser->buffer[parser->position++] = character;
                }
                break;

            case 2:
                if (character == '<') {
                    parser->state = 0;
                    insertNode(parser, parser->buffer);
                } else if (character == EOF) {
                    printf("Error: Missing closing tag.\n");
                    exit(1);
                } else {
                    parser->buffer[parser->position++] = character;
                }
                break;
        }
    }
}

void insertNode(struct Parser *parser, char *data) {
    Node *newNode = malloc(sizeof(Node));
    newNode->data = strdup(data);
    newNode->next = parser->head;
    parser->head = newNode;
}

int main() {
    struct Parser parser;
    initializeParser(&parser);
    parseXML(&parser);

    return 0;
}