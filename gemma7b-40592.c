//Gemma-7B DATASET v1.0 Category: Building a JSON Parser ; Style: calm
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_BUFFER_SIZE 1024

typedef struct JsonNode {
    char *key;
    char *value;
    struct JsonNode *next;
} JsonNode;

void parseJson(char *jsonString) {
    int i = 0;
    int length = strlen(jsonString);
    JsonNode *head = NULL;

    for (i = 0; i < length; i++) {
        if (jsonString[i] == '{') {
            head = malloc(sizeof(JsonNode));
            head->key = NULL;
            head->value = NULL;
            head->next = NULL;

            JsonNode *current = head;

            i++;
            while (jsonString[i] != '}') {
                if (jsonString[i] == '"') {
                    current->key = malloc(MAX_BUFFER_SIZE);
                    current->key = strcpy(current->key, &jsonString[i + 1]);
                    i += 2;
                } else if (jsonString[i] == ':') {
                    i++;
                    current->value = malloc(MAX_BUFFER_SIZE);
                    current->value = strcpy(current->value, &jsonString[i]);
                    i += 2;
                } else {
                    i++;
                }

                current = current->next;
            }

            if (head) {
                printf("JSON data:\n");
                traverseJson(head);
            }
        }
    }
}

void traverseJson(JsonNode *node) {
    if (node) {
        printf("%s: %s\n", node->key, node->value);
        traverseJson(node->next);
    }
}

int main() {
    char jsonString[] = "{ 'name': 'John Doe', 'age': 30, 'interests': ['music', 'reading', 'coding'] }";
    parseJson(jsonString);

    return 0;
}