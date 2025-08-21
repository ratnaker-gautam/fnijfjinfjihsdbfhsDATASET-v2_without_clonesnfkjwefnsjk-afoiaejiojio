//Gemma-7B DATASET v1.0 Category: Building a JSON Parser ; Style: accurate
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
    char *buffer = NULL;
    int length = 0;

    // Allocate memory for the buffer
    buffer = malloc(MAX_BUFFER_SIZE);

    // Copy the JSON string into the buffer
    strcpy(buffer, jsonString);

    // Calculate the length of the JSON string
    length = strlen(buffer);

    // Parse the JSON string
    parseJsonRecursive(head, buffer, length);

    // Free the buffer memory
    free(buffer);

    return head;
}

void parseJsonRecursive(JsonNode *head, char *buffer, int length) {
    int i = 0;
    char *key = NULL;
    char *value = NULL;
    JsonNode *newNode = NULL;

    // Iterate over the JSON string
    for (i = 0; i < length; i++) {
        // Check if the current character is a key
        if (buffer[i] == '"') {
            // Allocate memory for the key
            key = malloc(MAX_BUFFER_SIZE);

            // Copy the key from the JSON string
            strncpy(key, buffer + i + 1, strlen(buffer + i + 1));

            // Create a new JSON node
            newNode = malloc(sizeof(JsonNode));

            // Set the key and value of the new JSON node
            newNode->key = key;
            newNode->value = NULL;
            newNode->next = NULL;

            // Insert the new JSON node into the head of the linked list
            if (head == NULL) {
                head = newNode;
            } else {
                head->next = newNode;
            }
        }

        // Check if the current character is a colon
        if (buffer[i] == ':') {
            // Allocate memory for the value
            value = malloc(MAX_BUFFER_SIZE);

            // Skip the colon and copy the value from the JSON string
            strncpy(value, buffer + i + 2, strlen(buffer + i + 2));

            // Set the value of the new JSON node
            newNode->value = value;
        }
    }

    // Recursively parse the nested JSON objects
    parseJsonRecursive(head, buffer, length);
}

int main() {
    char *jsonString = "{ 'name': 'John Doe', 'age': 30, 'friends': [ 'Alice', 'Bob', 'Charlie' ] }";
    JsonNode *head = parseJson(jsonString);

    // Print the JSON data
    printf("Name: %s\n", head->key);
    printf("Value: %s\n", head->value);

    printf("Friends: ");
    for (JsonNode *node = head->next; node; node = node->next) {
        printf("%s, ", node->key);
    }

    printf("\n");

    return 0;
}