//Gemma-7B DATASET v1.0 Category: Error handling ; Style: modular
#include <stdio.h>
#include <stdlib.h>

#define MAX_SIZE 10

typedef struct Node {
    int data;
    struct Node* next;
} Node;

Node* createNode(int data) {
    Node* newNode = (Node*)malloc(sizeof(Node));
    newNode->data = data;
    newNode->next = NULL;

    return newNode;
}

int insertNode(Node* head, int data) {
    if (head == NULL) {
        return -1;
    }

    Node* newNode = createNode(data);

    if (newNode == NULL) {
        return -2;
    }

    if (head->next == NULL) {
        head->next = newNode;
    } else {
        insertNode(head->next, data);
    }

    return 0;
}

int main() {
    Node* head = NULL;

    insertNode(head, 10);
    insertNode(head, 20);
    insertNode(head, 30);

    if (head) {
        printf("%d ", head->data);
    } else {
        printf("List is empty");
    }

    return 0;
}