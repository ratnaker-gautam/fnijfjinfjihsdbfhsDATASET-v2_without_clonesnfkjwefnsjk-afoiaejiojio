//GEMINI-pro DATASET v1.0 Category: Bucket Sort Implementation ; Style: Sherlock Holmes
#include <stdio.h>
#include <stdlib.h>

typedef struct Node {
    int data;
    struct Node *next;
} Node;

void insertionSort(Node **head, int data) {
    Node *new_node = (Node *)malloc(sizeof(Node));
    new_node->data = data;
    new_node->next = NULL;

    if (*head == NULL) {
        *head = new_node;
        return;
    }

    Node *current = *head;
    Node *prev = NULL;

    while (current != NULL && current->data < data) {
        prev = current;
        current = current->next;
    }

    if (prev == NULL) {
        new_node->next = *head;
        *head = new_node;
    } else {
        prev->next = new_node;
        new_node->next = current;
    }
}

void bucketSort(int *input, int size) {
    Node **buckets = (Node **)malloc(sizeof(Node *) * size);

    for (int i = 0; i < size; i++) {
        buckets[i] = NULL;
    }

    for (int i = 0; i < size; i++) {
        insertionSort(&buckets[input[i]], input[i]);
    }

    int index = 0;
    for (int i = 0; i < size; i++) {
        Node *current = buckets[i];
        while (current != NULL) {
            input[index++] = current->data;
            current = current->next;
        }
    }

    for (int i = 0; i < size; i++) {
        free(buckets[i]);
    }
    free(buckets);
}

int main() {
    int input[] = {5, 3, 1, 7, 4, 1, 2, 8, 6};
    int size = sizeof(input) / sizeof(int);

    printf("Unsorted data:\n");
    for (int i = 0; i < size; i++) {
        printf("%d ", input[i]);
    }
    printf("\n");

    bucketSort(input, size);

    printf("Sorted data:\n");
    for (int i = 0; i < size; i++) {
        printf("%d ", input[i]);
    }
    printf("\n");

    return 0;
}