//Gemma-7B DATASET v1.0 Category: Building a JSON Parser ; Style: Claude Shannon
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
    char *buffer = malloc(MAX_BUFFER_SIZE);
    char *ptr = buffer;
    int i = 0;

    // Allocate memory for the key and value pointers in each JsonNode
    while (*jsonString) {
        if (*jsonString == '"') {
            ptr = strchr(jsonString, '"') + 1;
            int keyLength = strcspn(ptr, ",}:") - 1;
            head = insertJsonNode(head, keyLength, ptr);
            ptr += keyLength + 1;
        } else if (*jsonString == ':') {
            ptr = strchr(jsonString, ':') + 1;
            int valueLength = strcspn(ptr, "},]") - 1;
            head = insertJsonNode(head, valueLength, ptr);
            ptr += valueLength + 1;
        } else if (*jsonString == ',') {
            ptr = strchr(jsonString, ',') + 1;
        } else if (*jsonString == '}') {
            break;
        }
        jsonString++;
    }

    free(buffer);
    return head;
}

void insertJsonNode(JsonNode *head, int keyLength, char *ptr) {
    JsonNode *newNode = malloc(sizeof(JsonNode));
    newNode->key = malloc(keyLength + 1);
    newNode->value = malloc(MAX_BUFFER_SIZE);
    newNode->next = NULL;

    memcpy(newNode->key, ptr, keyLength);
    newNode->key[keyLength] = '\0';
    ptr += keyLength + 1;

    if (head) {
        newNode->next = head;
    }

    return head;
}

int main() {
    char *jsonString = "{'name': 'Claude Shannon', 'age': 100, 'interests': ['music', 'mathematics', 'probability']}";
    JsonNode *head = parseJson(jsonString);

    printf("Name: %s\n", head->key);
    printf("Age: %d\n", atoi(head->next->value));
    printf("Interests: ");
    for (JsonNode *node = head->next->next; node; node = node->next) {
        printf("%s, ", node->key);
    }
    printf("\n");

    return 0;
}