//Gemma-7B DATASET v1.0 Category: Building a JSON Parser ; Style: cheerful
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_BUFFER_SIZE 1024

typedef struct JsonNode {
    char *key;
    char *value;
    struct JsonNode *next;
} JsonNode;

JsonNode *parseJson(char *jsonString) {
    JsonNode *head = NULL;
    char *buffer = malloc(MAX_BUFFER_SIZE);
    strcpy(buffer, jsonString);

    // Parse JSON data recursively
    parseJsonRecursive(buffer, head);

    return head;
}

void parseJsonRecursive(char *buffer, JsonNode *head) {
    char *key = NULL;
    char *value = NULL;
    int i = 0;

    // Check if the buffer ends with a closing parenthesis
    if (buffer[i] == ')') {
        return;
    }

    // Find the key-value pair
    key = strchr(buffer, '"');
    value = strchr(buffer, ':') + 1;

    // Create a new JSON node
    JsonNode *newNode = malloc(sizeof(JsonNode));
    newNode->key = strdup(key);
    newNode->value = strdup(value);
    newNode->next = NULL;

    // Add the new node to the head
    if (head == NULL) {
        head = newNode;
    } else {
        head->next = newNode;
    }

    // Recursively parse the remaining JSON data
    parseJsonRecursive(value, head);
}

int main() {
    char *jsonString = "{ 'name': 'John Doe', 'age': 30 }";
    JsonNode *head = parseJson(jsonString);

    // Print the JSON data
    printf("Key: %s, Value: %s\n", head->key, head->value);

    return 0;
}