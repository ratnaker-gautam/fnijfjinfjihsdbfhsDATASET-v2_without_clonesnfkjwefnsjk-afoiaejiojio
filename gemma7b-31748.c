//Gemma-7B DATASET v1.0 Category: Building a JSON Parser ; Style: realistic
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
        struct JsonNode *array;
        struct JsonNode *object;
    } data;
    struct JsonNode *next;
} JsonNode;

JsonNode *jsonStringParser(char *jsonString) {
    JsonNode *head = NULL;
    JsonNode *tail = NULL;

    // Allocate memory for the first node
    head = (JsonNode *)malloc(sizeof(JsonNode));
    tail = head;

    // Parse the JSON string
    char *token = strtok(jsonString, ",");
    while (token) {
        // Create a new node
        tail->next = (JsonNode *)malloc(sizeof(JsonNode));
        tail = tail->next;

        // Set the node's type and data
        switch (*token) {
            case '"':
                tail->type = 's';
                tail->data.string = strdup(token + 1);
                break;
            case 'n':
                tail->type = 'n';
                tail->data.number = atoi(token + 1);
                break;
            case 'o':
                tail->type = 'o';
                tail->data.object = jsonStringParser(token + 1);
                break;
            case 'a':
                tail->type = 'a';
                tail->data.array = jsonStringParser(token + 1);
                break;
        }

        // Tokenize the next token
        token = strtok(NULL, ",");
    }

    return head;
}

int main() {
    char *jsonString = "{ 'name': 'John Doe', 'age': 30, 'interests': ['music', 'reading', 'coding'] }";
    JsonNode *rootNode = jsonStringParser(jsonString);

    // Print the JSON data
    printf("Name: %s\n", rootNode->data.object->data.string);
    printf("Age: %d\n", rootNode->data.object->data.number);
    printf("Interests: ");
    for (JsonNode *node = rootNode->data.object->data.array; node; node = node->next) {
        printf("%s, ", node->data.string);
    }
    printf("\n");

    return 0;
}