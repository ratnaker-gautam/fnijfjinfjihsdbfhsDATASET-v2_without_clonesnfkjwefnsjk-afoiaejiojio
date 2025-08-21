//Gemma-7B DATASET v1.0 Category: Greedy Algorithms ; Style: shocked
#include <stdio.h>
#include <stdlib.h>

#define MAX_HEAP_SIZE 1000

typedef struct Node {
    int data;
    struct Node* next;
} Node;

void insert(Node** head, int data) {
    Node* newNode = malloc(sizeof(Node));
    newNode->data = data;
    newNode->next = NULL;

    if (*head == NULL) {
        *head = newNode;
    } else {
        (*head)->next = newNode;
    }
}

void heapify(Node* head) {
    while (head) {
        int i = head->data;
        int j = 2 * i + 1;

        if (j <= MAX_HEAP_SIZE && head->next && head->next->data > i) {
            swap(head, head->next);
            head = head->next;
        } else {
            break;
        }
    }
}

void swap(Node* a, Node* b) {
    int temp = a->data;
    a->data = b->data;
    b->data = temp;
}

int main() {
    Node* head = NULL;

    insert(&head, 5);
    insert(&head, 3);
    insert(&head, 8);
    insert(&head, 2);
    insert(&head, 4);

    heapify(head);

    printf("Sorted list:");
    while (head) {
        printf(" %d ", head->data);
        head = head->next;
    }

    printf("\n");

    return 0;
}