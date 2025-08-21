//Gemma-7B DATASET v1.0 Category: Building a JSON Parser ; Style: energetic
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_BUFFER_SIZE 1024

typedef struct JsonNode {
    char type;
    union {
        int number;
        double decimal;
        char *string;
        struct JsonNode *object;
        struct JsonNode *array;
    } data;
    struct JsonNode *next;
} JsonNode;

void parseJson(char *jsonStr) {
    JsonNode *head = NULL;
    JsonNode *tail = NULL;
    int i = 0;
    int length = strlen(jsonStr);

    for (i = 0; i < length; i++) {
        switch (jsonStr[i]) {
            case '"':
                tail = insertNode(&head, tail, '"');
                break;
            case ' ':
                tail = insertNode(&head, tail, ' ');
                break;
            case ',':
                tail = insertNode(&head, tail, ',');
                break;
            case ':':
                tail = insertNode(&head, tail, ':');
                break;
            case '{' :
                tail = insertNode(&head, tail, '{');
                break;
            case '}':
                tail = insertNode(&head, tail, '}');
                break;
            case '[':
                tail = insertNode(&head, tail, '[');
                break;
            case ']':
                tail = insertNode(&head, tail, ']');
                break;
            default:
                tail = insertNode(&head, tail, jsonStr[i]);
                break;
        }
    }

    // Print the parsed JSON data
    traverseJson(head);
}

void traverseJson(JsonNode *node) {
    switch (node->type) {
        case 'n':
            printf("Number: %d\n", node->data.number);
            break;
        case 'd':
            printf("Decimal: %.2lf\n", node->data.decimal);
            break;
        case 's':
            printf("String: %s\n", node->data.string);
            break;
        case 'o':
            printf("Object: ");
            traverseJson(node->data.object);
            break;
        case 'a':
            printf("Array: ");
            traverseJson(node->data.array);
            break;
    }
}

void insertNode(JsonNode **head, JsonNode **tail, char value) {
    JsonNode *newNode = malloc(sizeof(JsonNode));
    newNode->type = value;
    newNode->next = NULL;

    if (*head == NULL) {
        *head = newNode;
    } else {
        (*tail)->next = newNode;
        *tail = newNode;
    }

    return newNode;
}

int main() {
    char jsonStr[] = "{ 'name': 'John Doe', 'age': 30, 'interests': ['music', 'reading', 'coding'] }";
    parseJson(jsonStr);

    return 0;
}