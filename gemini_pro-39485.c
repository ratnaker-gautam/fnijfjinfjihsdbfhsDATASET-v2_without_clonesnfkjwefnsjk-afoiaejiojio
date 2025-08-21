//GEMINI-pro DATASET v1.0 Category: Bucket Sort Implementation ; Style: futuristic
#include <stdio.h>
#include <stdlib.h>

#define BUCKET_COUNT 10

typedef struct Node {
    int data;
    struct Node *next;
} Node;

void insertion_sort(Node **head) {
    Node *current = *head;
    Node *previous = NULL;

    while (current != NULL) {
        Node *next = current->next;

        if (previous == NULL || current->data >= previous->data) {
            previous = current;
            current = next;
        } else {
            Node *new_node = malloc(sizeof(Node));
            new_node->data = current->data;

            previous->next = new_node;
            new_node->next = current;

            previous = new_node;
            current = next;
        }
    }

    *head = previous;
}

void bucket_sort(int *array, int size) {
    Node *buckets[BUCKET_COUNT];

    for (int i = 0; i < BUCKET_COUNT; i++) {
        buckets[i] = NULL;
    }

    for (int i = 0; i < size; i++) {
        int bucket_index = array[i] / BUCKET_COUNT;
        Node *new_node = malloc(sizeof(Node));
        new_node->data = array[i];
        new_node->next = NULL;

        if (buckets[bucket_index] == NULL) {
            buckets[bucket_index] = new_node;
        } else {
            Node *current = buckets[bucket_index];

            while (current->next != NULL && current->next->data < new_node->data) {
                current = current->next;
            }

            new_node->next = current->next;
            current->next = new_node;
        }
    }

    for (int i = 0; i < BUCKET_COUNT; i++) {
        insertion_sort(&buckets[i]);
    }

    int index = 0;

    for (int i = 0; i < BUCKET_COUNT; i++) {
        Node *current = buckets[i];

        while (current != NULL) {
            array[index++] = current->data;
            current = current->next;
        }
    }
}

int main() {
    int array[] = {5, 3, 1, 7, 4, 1, 2, 8, 6};
    int size = sizeof(array) / sizeof(array[0]);

    bucket_sort(array, size);

    for (int i = 0; i < size; i++) {
        printf("%d ", array[i]);
    }

    printf("\n");

    return 0;
}