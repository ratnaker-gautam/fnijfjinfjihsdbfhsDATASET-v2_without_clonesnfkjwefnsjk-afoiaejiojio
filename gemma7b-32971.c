//Gemma-7B DATASET v1.0 Category: Compression algorithms ; Style: irregular
#include <stdio.h>
#include <stdlib.h>

#define MAX_SIZE 1024

typedef struct Node {
    int data;
    struct Node* next;
} Node;

int main() {
    Node* head = NULL;
    int i, n, data, size = 0;

    printf("Enter the number of nodes: ");
    scanf("%d", &n);

    for (i = 0; i < n; i++) {
        printf("Enter the data for node %d: ", i + 1);
        scanf("%d", &data);
        insertNode(&head, data);
    }

    size = compress(head);
    printf("The size of the compressed list is: %d", size);

    return 0;
}

void insertNode(Node** head, int data) {
    Node* newNode = malloc(sizeof(Node));
    newNode->data = data;
    newNode->next = NULL;

    if (*head == NULL) {
        *head = newNode;
    } else {
        (*head)->next = newNode;
    }
}

int compress(Node* head) {
    Node* current = head;
    int size = 0, prevData = -1, count = 1;

    while (current) {
        if (prevData == current->data) {
            count++;
        } else {
            insertNode(&head, count);
            prevData = current->data;
            count = 1;
        }

        current = current->next;
    }

    insertNode(&head, count);

    return sizeOfList(head);
}

int sizeOfList(Node* head) {
    Node* current = head;
    int size = 0;

    while (current) {
        size++;
        current = current->next;
    }

    return size;
}