//Gemma-7B DATASET v1.0 Category: Building a JSON Parser ; Style: distributed
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <rpc/rpc.h>

#define SERVER_NAME "localhost"
#define PORT 8080

typedef struct JsonNode {
    char *key;
    char *value;
    struct JsonNode *next;
} JsonNode;

void parseJson(struct JsonNode **head, char *jsonString) {
    char *jsonStringPtr = jsonString;
    char *key = NULL;
    char *value = NULL;
    struct JsonNode *newNode = NULL;

    while (jsonStringPtr) {
        if (*jsonStringPtr == '"') {
            key = jsonStringPtr + 1;
            newNode = malloc(sizeof(struct JsonNode));
            newNode->key = strdup(key);
            newNode->value = NULL;
            newNode->next = NULL;

            if (*head == NULL) {
                *head = newNode;
            } else {
                (*head)->next = newNode;
            }

            jsonStringPtr += strlen(key) + 2;
        } else if (*jsonStringPtr == ':') {
            value = jsonStringPtr + 1;
            newNode->value = strdup(value);
            jsonStringPtr += strlen(value) + 2;
        }
    }
}

int main() {
    struct JsonNode *head = NULL;
    char *jsonString = "{ 'name': 'John Doe', 'age': 30 }";
    parseJson(&head, jsonString);

    printf("Key: %s, Value: %s\n", head->key, head->value);
    printf("Key: %s, Value: %s\n", (head->next)->key, (head->next)->value);

    return 0;
}