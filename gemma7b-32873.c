//Gemma-7B DATASET v1.0 Category: Building a JSON Parser ; Style: invasive
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_BUFFER_SIZE 1024

typedef struct JsonNode {
    char *key;
    char *value;
    struct JsonNode *next;
} JsonNode;

void parseJson(char *jsonString) {
    int i = 0;
    int jsonStringLength = strlen(jsonString);
    char *buffer = malloc(MAX_BUFFER_SIZE);
    strcpy(buffer, jsonString);

    // Allocate memory for the root node
    JsonNode *root = malloc(sizeof(JsonNode));
    root->key = NULL;
    root->value = NULL;
    root->next = NULL;

    // Traverse the JSON string
    while (i < jsonStringLength) {
        // Check for opening curly brace
        if (buffer[i] == '{') {
            // Allocate memory for a new node
            JsonNode *newNode = malloc(sizeof(JsonNode));
            newNode->key = malloc(MAX_BUFFER_SIZE);
            newNode->value = malloc(MAX_BUFFER_SIZE);
            newNode->next = NULL;

            // Parse the key-value pair
            int keyStart = i + 1;
            int keyEnd = buffer[keyStart] == '"' ? keyStart : keyEnd;
            strcpy(newNode->key, buffer + keyStart);

            int valueStart = keyEnd + 1;
            int valueEnd = buffer[valueStart] == '"' ? valueStart : valueEnd;
            strcpy(newNode->value, buffer + valueStart);

            // Add the new node to the root node
            if (root->next == NULL) {
                root->next = newNode;
            } else {
                root->next->next = newNode;
            }
        }

        i++;
    }

    // Free the memory allocated for the buffer and nodes
    free(buffer);
    free(root);
}

int main() {
    char *jsonString = "{ 'name': 'John Doe', 'age': 30 }";
    parseJson(jsonString);

    return 0;
}