//Gemma-7B DATASET v1.0 Category: Building a JSON Parser ; Style: complete
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_BUFFER_SIZE 1024

typedef struct JsonNode {
    char type;
    union {
        struct JsonNode* child;
        struct JsonNode** siblings;
        char* stringValue;
        int numberValue;
    } data;
} JsonNode;

void parseJson(char* jsonStr) {
    JsonNode* root = NULL;
    parseJsonRecursive(jsonStr, &root);
    // Use the root node to process the JSON data
    printf("JSON data: %s", root->data.stringValue);
    freeJsonNode(root);
}

void parseJsonRecursive(char* jsonStr, JsonNode** root) {
    JsonNode* newNode = malloc(sizeof(JsonNode));
    newNode->type = 'o';
    *root = newNode;

    // Check for quotes to identify strings
    if (jsonStr[0] == '"') {
        newNode->type = 's';
        newNode->data.stringValue = strdup(jsonStr);
    }
    // Check for brackets to identify arrays
    else if (jsonStr[0] == '[') {
        newNode->type = 'a';
        newNode->data.siblings = malloc(MAX_BUFFER_SIZE);
        parseJsonRecursive(jsonStr + 1, &newNode->data.siblings);
    }
    // Otherwise, it's a number or a key-value pair
    else {
        newNode->type = 'n';
        newNode->data.numberValue = atoi(jsonStr);
    }

    jsonStr++;
    parseJsonRecursive(jsonStr, root);
}

void freeJsonNode(JsonNode* node) {
    free(node->data.siblings);
    free(node);
}

int main() {
    char jsonStr[] = "{ 'name': 'John Doe', 'age': 30 }";
    parseJson(jsonStr);
    return 0;
}