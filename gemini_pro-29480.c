//GEMINI-pro DATASET v1.0 Category: Bucket Sort Implementation ; Style: expert-level
#include <stdio.h>
#include <stdlib.h>

#define BUCKET_SIZE 10

typedef struct bucket_node {
    int value;
    struct bucket_node *next;
} bucket_node;

typedef struct bucket {
    bucket_node *head;
    bucket_node *tail;
} bucket;

void bucket_sort(int *arr, int size) {
    // Create buckets
    bucket buckets[BUCKET_SIZE];
    for (int i = 0; i < BUCKET_SIZE; i++) {
        buckets[i].head = NULL;
        buckets[i].tail = NULL;
    }

    // Distribute elements into buckets
    for (int i = 0; i < size; i++) {
        int bucket_index = arr[i] / BUCKET_SIZE;
        bucket_node *new_node = (bucket_node *)malloc(sizeof(bucket_node));
        new_node->value = arr[i];
        new_node->next = NULL;

        if (buckets[bucket_index].head == NULL) {
            buckets[bucket_index].head = new_node;
            buckets[bucket_index].tail = new_node;
        } else {
            buckets[bucket_index].tail->next = new_node;
            buckets[bucket_index].tail = new_node;
        }
    }

    // Sort elements in each bucket
    for (int i = 0; i < BUCKET_SIZE; i++) {
        bucket_node *current = buckets[i].head;
        while (current != NULL) {
            bucket_node *next = current->next;
            int j;
            for (j = i - 1; j >= 0 && current->value < buckets[j].tail->value; j--) {
                buckets[j + 1].tail->next = buckets[j].tail;
                buckets[j].tail = current;
                buckets[j + 1].tail = next;
            }
            current = next;
        }
    }

    // Concatenate sorted buckets into the original array
    int index = 0;
    for (int i = 0; i < BUCKET_SIZE; i++) {
        bucket_node *current = buckets[i].head;
        while (current != NULL) {
            arr[index++] = current->value;
            current = current->next;
        }
    }
}

int main() {
    int arr[] = {99, 88, 77, 66, 55, 44, 33, 22, 11, 0};
    int size = sizeof(arr) / sizeof(arr[0]);

    printf("Unsorted array:");
    for (int i = 0; i < size; i++) {
        printf(" %d", arr[i]);
    }
    printf("\n");

    bucket_sort(arr, size);

    printf("Sorted array:");
    for (int i = 0; i < size; i++) {
        printf(" %d", arr[i]);
    }
    printf("\n");

    return 0;
}