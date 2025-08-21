//Gemma-7B DATASET v1.0 Category: Building a JSON Parser ; Style: energetic
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define JSON_ERROR -1

typedef struct JsonNode {
    char *key;
    struct JsonNode *next;
    union {
        int number;
        double decimal;
        char *string;
    } data;
} JsonNode;

JsonNode *parseJson(char *jsonStr) {
    JsonNode *head = NULL;
    JsonNode *currNode = NULL;
    int i = 0;
    char quote = '"';

    while (jsonStr[i] && i < 100) {
        switch (jsonStr[i]) {
            case '"':
                if (currNode) {
                    currNode->data.string = malloc(10);
                    strcpy(currNode->data.string, jsonStr + i + 1);
                } else {
                    head = malloc(sizeof(JsonNode));
                    currNode = head;
                    currNode->key = NULL;
                    currNode->next = NULL;
                    currNode->data.string = malloc(10);
                    strcpy(currNode->data.string, jsonStr + i + 1);
                }
                i += 2;
                break;
            case ' ':
                if (currNode) {
                    currNode->next = malloc(sizeof(JsonNode));
                    currNode = currNode->next;
                    currNode->key = NULL;
                    currNode->next = NULL;
                    currNode->data.string = NULL;
                }
                i++;
                break;
            case ':':
                if (currNode) {
                    currNode->key = malloc(10);
                    strcpy(currNode->key, jsonStr + i + 1);
                }
                i++;
                break;
            case ',':
                if (currNode) {
                    currNode->next = malloc(sizeof(JsonNode));
                    currNode = currNode->next;
                    currNode->key = NULL;
                    currNode->next = NULL;
                    currNode->data.string = NULL;
                }
                i++;
                break;
            default:
                i++;
                break;
        }
    }

    return head;
}

int main() {
    char *jsonStr = "{ 'name': 'John Doe', 'age': 30 }";
    JsonNode *head = parseJson(jsonStr);

    if (head) {
        for (JsonNode *currNode = head; currNode; currNode = currNode->next) {
            printf("Key: %s, Value: %s\n", currNode->key, currNode->data.string);
        }
    } else {
        printf("Error parsing JSON string.\n");
    }

    return 0;
}