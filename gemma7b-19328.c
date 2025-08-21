//Gemma-7B DATASET v1.0 Category: Building a JSON Parser ; Style: Alan Turing
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_BUFFER_SIZE 1024

typedef struct JsonNode {
    char type;
    union {
        int number;
        char *string;
        struct JsonNode *object;
        struct JsonNode **array;
    } data;
    struct JsonNode *next;
} JsonNode;

void parseJson(char *jsonStr) {
    JsonNode *head = NULL;
    JsonNode *currentNode = NULL;
    int i = 0;
    int state = 0; // 0 - start, 1 - object, 2 - array

    for (i = 0; i < MAX_BUFFER_SIZE && jsonStr[i] != '\0'; i++) {
        switch (state) {
            case 0:
                if (jsonStr[i] == '{') {
                    currentNode = malloc(sizeof(JsonNode));
                    currentNode->type = 'o';
                    currentNode->data.object = NULL;
                    currentNode->next = NULL;
                    if (head == NULL) {
                        head = currentNode;
                    } else {
                        currentNode->next = head;
                        head = currentNode;
                    }
                    state = 1;
                } else if (jsonStr[i] == '[') {
                    currentNode = malloc(sizeof(JsonNode));
                    currentNode->type = 'a';
                    currentNode->data.array = NULL;
                    currentNode->next = NULL;
                    if (head == NULL) {
                        head = currentNode;
                    } else {
                        currentNode->next = head;
                        head = currentNode;
                    }
                    state = 2;
                }
                break;
            case 1:
                if (jsonStr[i] == '}') {
                    state = 0;
                } else if (jsonStr[i] == '"') {
                    currentNode->data.string = malloc(MAX_BUFFER_SIZE);
                    memcpy(currentNode->data.string, &jsonStr[i], MAX_BUFFER_SIZE);
                }
                break;
            case 2:
                if (jsonStr[i] == ']') {
                    state = 0;
                } else if (jsonStr[i] == '"') {
                    currentNode->data.string = malloc(MAX_BUFFER_SIZE);
                    memcpy(currentNode->data.string, &jsonStr[i], MAX_BUFFER_SIZE);
                }
                break;
        }
    }

    printf("JSON data:\n");
    printJson(head);
}

void printJson(JsonNode *node) {
    switch (node->type) {
        case 'o':
            printf("Object:\n");
            printJson(node->data.object);
            break;
        case 'a':
            printf("Array:\n");
            printJson(node->data.array);
            break;
        case 'n':
            printf("Number: %d\n", node->data.number);
            break;
        case 's':
            printf("String: %s\n", node->data.string);
            break;
    }
}

int main() {
    char jsonStr[] = "{ 'name': 'Alan Turing', 'age': 105, 'interests': [ 'mathematics', 'computer science' ] }";
    parseJson(jsonStr);

    return 0;
}