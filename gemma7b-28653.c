//Gemma-7B DATASET v1.0 Category: Building a JSON Parser ; Style: grateful
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_BUFFER_SIZE 1024

typedef struct JsonNode {
    char *key;
    char *value;
    struct JsonNode *next;
} JsonNode;

JsonNode *jsonStringParser(char *jsonString) {
    JsonNode *head = NULL;
    char *buffer = malloc(MAX_BUFFER_SIZE);
    char *jsonStringCopy = strdup(jsonString);

    // Tokenization
    char *token = strtok(jsonStringCopy, ",");
    while (token) {
        JsonNode *newNode = malloc(sizeof(JsonNode));
        newNode->key = strdup(token);
        token = strtok(NULL, ",");

        // Value parsing
        newNode->value = "";
        if (token) {
            newNode->value = strdup(token);
            token = strtok(NULL, "");
        }

        if (head) {
            head->next = newNode;
        } else {
            head = newNode;
        }
    }

    free(buffer);
    free(jsonStringCopy);
    return head;
}

int main() {
    char *jsonString = "{ 'name': 'John Doe', 'age': 30 }";
    JsonNode *rootNode = jsonStringParser(jsonString);

    printf("Key: %s, Value: %s\n", rootNode->key, rootNode->value);

    return 0;
}