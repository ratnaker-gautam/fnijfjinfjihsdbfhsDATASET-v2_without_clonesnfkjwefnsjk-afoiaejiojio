//Gemma-7B DATASET v1.0 Category: Syntax parsing ; Style: protected
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_BUFFER_SIZE 1024

typedef struct Node {
    char data;
    struct Node* next;
} Node;

Node* createNode(char data) {
    Node* newNode = malloc(sizeof(Node));
    newNode->data = data;
    newNode->next = NULL;
    return newNode;
}

void insertAtTail(Node* head, char data) {
    Node* newNode = createNode(data);
    if (head == NULL) {
        head = newNode;
    } else {
        head->next = newNode;
    }
    head = newNode;
}

void parseCSyntax(char* sourceCode) {
    Node* head = NULL;
    char* currentPosition = sourceCode;
    char token[MAX_BUFFER_SIZE];

    while (currentPosition) {
        // Identify the token
        currentPosition = strtok(currentPosition, "()[]{},:;+-*/%=<>|");
        strcpy(token, currentPosition);

        // Insert the token into the linked list
        insertAtTail(head, token[0]);
    }

    // Print the tokens
    for (Node* node = head; node; node = node->next) {
        printf("%c ", node->data);
    }

    printf("\n");
}

int main() {
    char* sourceCode = "int main() {\n  printf(\"Hello, world!\");\n}";

    parseCSyntax(sourceCode);

    return 0;
}