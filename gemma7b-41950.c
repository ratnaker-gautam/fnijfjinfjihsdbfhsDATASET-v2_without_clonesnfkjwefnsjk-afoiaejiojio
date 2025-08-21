//Gemma-7B DATASET v1.0 Category: Building a JSON Parser ; Style: Sherlock Holmes
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_BUFFER_SIZE 1024

typedef struct Node {
    char *key;
    struct Node *next;
    void *value;
} Node;

Node *newNode(char *key, void *value) {
    Node *node = (Node *)malloc(sizeof(Node));
    node->key = strdup(key);
    node->value = value;
    node->next = NULL;
    return node;
}

void parseJSON(char *jsonStr) {
    Node *head = NULL;
    int i = 0;
    int state = 0; // 0: neutral, 1: key, 2: value

    for (i = 0; jsonStr[i] != '\0'; i++) {
        switch (state) {
            case 0:
                if (jsonStr[i] == '"') {
                    state = 1;
                }
                break;
            case 1:
                if (jsonStr[i] == ':') {
                    state = 2;
                } else if (jsonStr[i] == '"') {
                    state = 0;
                    newNode(jsonStr + i - 1, head);
                }
                break;
            case 2:
                if (jsonStr[i] == '"') {
                    state = 0;
                    newNode(jsonStr + i - 1, head);
                } else if (jsonStr[i] == ',') {
                    state = 0;
                } else if (jsonStr[i] == '}') {
                    state = 0;
                }
                break;
        }
    }

    // Print the JSON data
    Node *current = head;
    while (current) {
        printf("Key: %s, Value: %p\n", current->key, current->value);
        current = current->next;
    }
}

int main() {
    char jsonStr[] = "{ 'name': 'Sherlock Holmes', 'address': '221B Baker Street' }";
    parseJSON(jsonStr);

    return 0;
}