//Gemma-7B DATASET v1.0 Category: Building a JSON Parser ; Style: careful
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_BUFFER_SIZE 1024

typedef struct Node {
    char *data;
    struct Node *next;
} Node;

typedef struct JsonParser {
    Node **head;
    int currentPosition;
    char **jsonString;
    int jsonLength;
} JsonParser;

JsonParser *jsonStringParser(char **jsonString, int jsonLength) {
    JsonParser *parser = malloc(sizeof(JsonParser));
    parser->head = NULL;
    parser->currentPosition = 0;
    parser->jsonString = jsonString;
    parser->jsonLength = jsonLength;

    return parser;
}

void parseJson(JsonParser *parser) {
    char currentChar;
    int i = 0;

    while (i < parser->jsonLength) {
        currentChar = parser->jsonString[i];

        switch (currentChar) {
            case '"':
                parser->head = insertNode(parser->head, parser->jsonString[i - 1]);
                break;
            case ':':
                parser->head = insertNode(parser->head, parser->jsonString[i - 1]);
                break;
            case ',':
                parser->head = insertNode(parser->head, parser->jsonString[i - 1]);
                break;
            case ' ':
                break;
            default:
                parser->head = insertNode(parser->head, parser->jsonString[i]);
                break;
        }

        i++;
    }
}

void insertNode(Node **head, char data) {
    Node *newNode = malloc(sizeof(Node));
    newNode->data = malloc(sizeof(char));
    newNode->data[0] = data;
    newNode->next = NULL;

    if (*head == NULL) {
        *head = newNode;
    } else {
        (*head)->next = newNode;
    }

    return newNode;
}

int main() {
    char *jsonString = "{ 'name': 'John Doe', 'age': 30 }";
    int jsonLength = strlen(jsonString);

    JsonParser *parser = jsonStringParser(jsonString, jsonLength);
    parseJson(parser);

    // Print the parsed JSON data
    Node *node = parser->head;
    while (node) {
        printf("%s ", node->data);
    }

    return 0;
}