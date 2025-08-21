//Gemma-7B DATASET v1.0 Category: Building a JSON Parser ; Style: satisfied
#include <stdio.h>
#include <string.h>
#include <stdlib.h>

#define MAX_BUFFER_SIZE 1024

typedef struct JsonNode {
    char *key;
    char *value;
    struct JsonNode *next;
} JsonNode;

JsonNode *parseJson(char *jsonString) {
    JsonNode *head = NULL;
    int i = 0;
    int state = 0; // 0: normal, 1: in string, 2: in array
    char buffer[MAX_BUFFER_SIZE];

    while (jsonString[i] && state != 2) {
        switch (jsonString[i]) {
            case '"':
                state = 1;
                break;
            case '[':
                state = 2;
                break;
            case ':':
                head = insertJsonNode(head, jsonString[i - 1]);
                break;
            default:
                buffer[i] = jsonString[i];
                i++;
        }
    }

    return head;
}

void insertJsonNode(JsonNode *head, char value) {
    JsonNode *newNode = malloc(sizeof(JsonNode));
    newNode->key = NULL;
    newNode->value = malloc(1);
    newNode->value[0] = value;
    newNode->next = NULL;

    if (head == NULL) {
        head = newNode;
    } else {
        head->next = newNode;
    }

    return head;
}

int main() {
    char *jsonString = "{ 'name': 'John Doe', 'age': 30 }";
    JsonNode *head = parseJson(jsonString);

    printf("Key: %s, Value: %s\n", head->key, head->value);
    printf("Key: %s, Value: %s\n", head->next->key, head->next->value);

    return 0;
}