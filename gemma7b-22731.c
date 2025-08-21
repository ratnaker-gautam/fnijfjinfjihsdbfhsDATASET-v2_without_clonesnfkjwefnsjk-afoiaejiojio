//Gemma-7B DATASET v1.0 Category: Building a JSON Parser ; Style: dynamic
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_BUFFER_SIZE 1024

typedef struct Node {
    char *data;
    struct Node *next;
} Node;

void parseJson(char *jsonString) {
    int i = 0;
    Node *head = NULL;
    Node *tail = NULL;

    for (i = 0; jsonString[i] != '\0'; i++) {
        switch (jsonString[i]) {
            case '{':
                tail = newNode(&head);
                tail->data = malloc(MAX_BUFFER_SIZE);
                break;
            case '}':
                tail = head;
                break;
            case '"':
                tail->data = malloc(MAX_BUFFER_SIZE);
                break;
            default:
                tail->data = realloc(tail->data, MAX_BUFFER_SIZE * 2);
                tail->data[0] = jsonString[i];
                tail->data[1] = '\0';
                tail = tail->next;
                break;
        }
    }

    printf("JSON data parsed:\n");
    printJson(head);
}

void printJson(Node *node) {
    while (node) {
        printf("%s", node->data);
        if (node->next) {
            printf(", ");
        }
        node = node->next;
    }
    printf("\n");
}

void newNode(Node **head) {
    Node *new_node = malloc(sizeof(Node));
    *head = new_node;
    new_node->next = NULL;
    new_node->data = NULL;
}

int main() {
    char jsonString[] = "{ 'name': 'John Doe', 'age': 30 }";
    parseJson(jsonString);

    return 0;
}