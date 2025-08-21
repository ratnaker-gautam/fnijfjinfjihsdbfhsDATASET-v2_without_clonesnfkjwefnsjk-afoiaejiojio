//Gemma-7B DATASET v1.0 Category: Building a JSON Parser ; Style: Sherlock Holmes
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_BUFFER_SIZE 1024

typedef struct Node {
    char *data;
    struct Node *next;
} Node;

Node *insertNode(Node *head, char *data) {
    Node *newNode = (Node *)malloc(sizeof(Node));
    newNode->data = strdup(data);
    newNode->next = NULL;

    if (head == NULL) {
        head = newNode;
    } else {
        head->next = newNode;
    }

    return head;
}

int main() {
    char *jsonString = "{"
        "name: \"Sherlock Holmes\", "
        "address: \"221B Baker Street\", "
        "occupation: \"Detective\""
    "}";

    Node *head = NULL;
    char *token = strtok(jsonString, ",");

    while (token) {
        char *key = strtok(token, ":") + 1;
        char *value = strtok(NULL, ",") ? strtok(NULL, "") : "";

        insertNode(head, key);
        insertNode(head, value);
        token = strtok(NULL, ",");
    }

    printf("Name: %s\n", head->next->data);
    printf("Address: %s\n", head->next->next->data);
    printf("Occupation: %s\n", head->next->next->next->data);

    return 0;
}