//Gemma-7B DATASET v1.0 Category: Building a JSON Parser ; Style: happy
#include <stdio.h>
#include <string.h>
#include <stdlib.h>

#define MAX_BUFFER_SIZE 256

typedef struct JSONNode {
    char type;
    union {
        int number;
        double decimal;
        char* string;
        struct JSONNode* object;
        struct JSONNode* array;
    } data;
    struct JSONNode* next;
} JSONNode;

JSONNode* parseJSON(char* json_string) {
    JSONNode* head = NULL;
    JSONNode* tail = NULL;
    char* buffer = NULL;
    int buffer_size = 0;

    // Allocate memory for the JSON parser
    buffer = malloc(MAX_BUFFER_SIZE);

    // Copy the JSON string into the buffer
    strcpy(buffer, json_string);

    // Parse the JSON string
    parseJSONRecursive(buffer, head, tail);

    // Free the buffer
    free(buffer);

    return head;
}

void parseJSONRecursive(char* json_string, JSONNode* head, JSONNode* tail) {
    JSONNode* node = NULL;

    // Check if the JSON string ends with a closing brace
    if (json_string[0] == '}' || json_string[0] == ']') {
        return;
    }

    // Create a new JSON node
    node = malloc(sizeof(JSONNode));

    // Set the node type
    node->type = 'o';

    // Set the node data
    node->data.object = tail;

    // Copy the key-value pair from the JSON string
    char* key = strchr(json_string, ':');
    node->data.string = strdup(key + 1);

    // Move the pointer to the next key-value pair
    json_string = strchr(key, ',') ? strchr(key, ',') + 1 : json_string + 1;

    // Recursively parse the remaining JSON string
    parseJSONRecursive(json_string, head, node);

    // Add the node to the tail of the JSON object
    tail = node;

    // If the head of the JSON object is NULL, set it to the node
    if (head == NULL) {
        head = node;
    }
}

int main() {
    char* json_string = "{ 'name': 'John Doe', 'age': 30, 'interests': ['music', 'reading', 'coding'] }";
    JSONNode* head = parseJSON(json_string);

    // Print the JSON data
    printf("Name: %s\n", head->data.object->data.string);
    printf("Age: %d\n", head->data.object->data.number);
    printf("Interests: ");
    for (JSONNode* node = head->data.object->data.array; node; node = node->next) {
        printf("%s, ", node->data.string);
    }

    return 0;
}