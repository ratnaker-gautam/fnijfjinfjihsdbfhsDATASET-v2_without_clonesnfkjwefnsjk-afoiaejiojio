//Gemma-7B DATASET v1.0 Category: Building a JSON Parser ; Style: cheerful
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_BUFFER_SIZE 1024

typedef struct JsonNode {
    char type;
    union {
        struct JsonNode* child;
        int number;
        char* string;
    } data;
} JsonNode;

JsonNode* parseJson(char* jsonStr) {
    JsonNode* root = NULL;
    // Allocate memory for the root node
    root = (JsonNode*)malloc(sizeof(JsonNode));
    root->type = 'o';
    root->data.string = strdup(jsonStr);

    // Parse the JSON string
    parseJsonRecursive(root, jsonStr);

    return root;
}

void parseJsonRecursive(JsonNode* node, char* jsonStr) {
    // Iterate over the JSON string
    char* currentKey = NULL;
    char* value = NULL;
    char* pos = jsonStr;

    // Find the next key-value pair
    while (pos = strchr(pos, ':')) {
        // Extract the key-value pair
        currentKey = pos - strchr(pos, '"') - 1;
        value = strchr(pos + 2, '"') + 1;

        // Create a child node if necessary
        if (node->data.child == NULL) {
            node->data.child = (JsonNode*)malloc(sizeof(JsonNode));
            node->data.child->type = 'o';
            node->data.child->data.string = strdup(value);
            node->data.child = node->data.child->data.child;
        } else {
            node = node->data.child;
            node->type = 'a';
            node->data.string = strdup(value);
            node = node->data.child;
        }

        // Move to the next key-value pair
        pos = strchr(value, ',') ? strchr(value, ',') : NULL;
    }

    // Return the root node
    return;
}

int main() {
    char* jsonStr = "{'name': 'John Doe', 'age': 30, 'interests': ['music', 'reading', 'coding']}";

    JsonNode* root = parseJson(jsonStr);

    // Print the JSON data
    printf("Name: %s\n", root->data.string);
    printf("Age: %d\n", root->data.child->data.number);
    printf("Interests: ");
    for (JsonNode* node = root->data.child->data.child; node; node = node->data.child) {
        printf("%s, ", node->data.string);
    }
    printf("\n");

    return 0;
}