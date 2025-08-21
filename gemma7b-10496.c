//Gemma-7B DATASET v1.0 Category: Sorting ; Style: imaginative
#include <stdio.h>
#include <stdlib.h>

#define MAX 100

typedef struct node {
    int data;
    struct node* next;
} node;

void insert(node* head, int data) {
    node* newNode = malloc(sizeof(node));
    newNode->data = data;
    newNode->next = NULL;

    if (head == NULL) {
        head = newNode;
    } else {
        head->next = newNode;
    }
}

void sort(node* head) {
    node* current = head;
    node* previous = NULL;
    int i = 0;

    while (current) {
        int currentData = current->data;
        int j = i + 1;

        for (node* comparison = current->next; comparison; comparison) {
            if (currentData < comparison->data) {
                swap(current, comparison);
                previous = current;
            }
        }

        i++;
    }

    if (previous) {
        previous->next = NULL;
    }
}

void swap(node* a, node* b) {
    int temp = a->data;
    a->data = b->data;
    b->data = temp;
}

int main() {
    node* head = NULL;
    insert(head, 5);
    insert(head, 3);
    insert(head, 8);
    insert(head, 2);
    insert(head, 4);

    sort(head);

    node* current = head;
    while (current) {
        printf("%d ", current->data);
        current = current->next;
    }

    printf("\n");

    return 0;
}