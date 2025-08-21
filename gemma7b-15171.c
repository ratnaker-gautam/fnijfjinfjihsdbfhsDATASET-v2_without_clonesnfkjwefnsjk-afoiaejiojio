//Gemma-7B DATASET v1.0 Category: Building a JSON Parser ; Style: unmistakable
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>

#define MAX_BUFFER_SIZE 1024

typedef struct JsonNode {
    char type;
    union {
        struct JsonNode* child;
        struct JsonNode** siblings;
        int number;
        char* string;
    } data;
} JsonNode;

JsonNode* parseJson(char* jsonStr) {
    JsonNode* node = malloc(sizeof(JsonNode));
    node->type = 'o';
    node->data.siblings = NULL;

    // Allocate memory for the JSON string
    node->data.string = malloc(MAX_BUFFER_SIZE);
    strcpy(node->data.string, jsonStr);

    // Parse the JSON string
    parseJsonRecursive(node, jsonStr);

    return node;
}

void parseJsonRecursive(JsonNode* node, char* jsonStr) {
    // Identify the next JSON element
    char* nextElement = strchr(node->data.string, ',') ? strchr(node->data.string, ',') : NULL;

    // If the element is an object, parse its children
    if (node->type == 'o') {
        parseJsonObject(node, nextElement);
    }

    // If the element is an array, parse its children
    else if (node->type == 'a') {
        parseJsonArray(node, nextElement);
    }

    // If the element is a number or string, store it
    else {
        node->type = 'n';
        node->data.number = atoi(node->data.string);
    }
}

void parseJsonObject(JsonNode* node, char* nextElement) {
    // Parse the key-value pairs
    char* key = strchr(node->data.string, ':') ? strchr(node->data.string, ':') : NULL;
    char* value = strchr(key, ',') ? strchr(key, ',') : NULL;

    // Create a child node for each key-value pair
    JsonNode* childNode = malloc(sizeof(JsonNode));
    childNode->type = 'o';
    childNode->data.siblings = NULL;

    // Store the key and value in the child node
    childNode->data.string = malloc(MAX_BUFFER_SIZE);
    strcpy(childNode->data.string, key);

    node->data.siblings = childNode;

    // Parse the remaining key-value pairs
    if (value) {
        parseJsonObject(childNode, nextElement);
    }
}

void parseJsonArray(JsonNode* node, char* nextElement) {
    // Parse the elements of the array
    char* element = strchr(node->data.string, '}') ? strchr(node->data.string, '}') : NULL;

    // Create a child node for each element
    JsonNode* childNode = malloc(sizeof(JsonNode));
    childNode->type = 'o';
    childNode->data.siblings = NULL;

    // Store the element in the child node
    childNode->data.string = malloc(MAX_BUFFER_SIZE);
    strcpy(childNode->data.string, element);

    node->data.siblings = childNode;

    // Parse the remaining elements
    if (element) {
        parseJsonArray(childNode, nextElement);
    }
}

int main() {
    char* jsonStr = "{ 'name': 'John Doe', 'age': 30, 'friends': [ 'Alice', 'Bob', 'Charlie' ] }";

    JsonNode* node = parseJson(jsonStr);

    // Print the JSON data
    printf("Name: %s\n", node->data.string);
    printf("Age: %d\n", node->data.number);
    printf("Friends: ");
    for (JsonNode* child = node->data.siblings; child; child = child->data.siblings) {
        printf("%s, ", child->data.string);
    }
    printf("\n");

    return 0;
}