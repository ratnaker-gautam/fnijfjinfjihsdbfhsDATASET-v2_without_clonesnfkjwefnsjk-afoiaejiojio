//Gemma-7B DATASET v1.0 Category: Building a JSON Parser ; Style: portable
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_BUFFER_SIZE 1024

typedef struct JsonNode {
    char *value;
    struct JsonNode *next;
    struct JsonNode *child;
} JsonNode;

void parseJson(char *jsonStr) {
    int len = strlen(jsonStr);
    JsonNode *root = NULL;

    // Allocate memory for the root node
    root = (JsonNode *)malloc(sizeof(JsonNode));
    root->value = (char *)malloc(MAX_BUFFER_SIZE);
    strcpy(root->value, jsonStr);

    // Parse the JSON string
    parseJsonRecursive(root);

    // Print the JSON data
    printJson(root);
}

void parseJsonRecursive(JsonNode *node) {
    // Check if the node is a leaf node
    if (node->child == NULL) {
        // It's a leaf node, print its value
        printf("%s ", node->value);
    } else {
        // It's an intermediate node, print its value and children
        printf("%s ", node->value);
        parseJsonRecursive(node->child);
    }
}

void printJson(JsonNode *node) {
    // Print the node's value
    printf("%s ", node->value);

    // Print the node's children
    if (node->child) {
        printJson(node->child);
    }
}

int main() {
    char jsonStr[] = "{ 'name': 'John Doe', 'age': 30, 'interests': ['music', 'reading', 'coding'] }";
    parseJson(jsonStr);
    return 0;
}