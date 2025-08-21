//GEMINI-pro DATASET v1.0 Category: Bucket Sort Implementation ; Style: unmistakable
#include <stdio.h>
#include <stdlib.h>
#include <math.h>

#define BUCKET_SIZE 10

typedef struct bucket_element {
    int value;
    struct bucket_element *next;
} bucket_element;

typedef struct bucket {
    bucket_element *head;
    bucket_element *tail;
} bucket;

void bucket_sort(int arr[], int size) {
    // Create buckets
    bucket buckets[BUCKET_SIZE];
    for (int i = 0; i < BUCKET_SIZE; i++) {
        buckets[i].head = NULL;
        buckets[i].tail = NULL;
    }

    // Insert elements into buckets
    for (int i = 0; i < size; i++) {
        int bucket_index = floor(arr[i] / BUCKET_SIZE);
        bucket_element *new_element = (bucket_element *)malloc(sizeof(bucket_element));
        new_element->value = arr[i];
        new_element->next = NULL;

        if (buckets[bucket_index].head == NULL) {
            buckets[bucket_index].head = new_element;
            buckets[bucket_index].tail = new_element;
        } else {
            buckets[bucket_index].tail->next = new_element;
            buckets[bucket_index].tail = new_element;
        }
    }

    // Sort elements in buckets
    for (int i = 0; i < BUCKET_SIZE; i++) {
        bucket_element *current = buckets[i].head;
        while (current != NULL) {
            current->next = NULL;
            current = current->next;
        }
    }

    // Merge buckets
    int index = 0;
    for (int i = 0; i < BUCKET_SIZE; i++) {
        bucket_element *current = buckets[i].head;
        while (current != NULL) {
            arr[index++] = current->value;
            current = current->next;
        }
    }
}

int main() {
    // Get input array
    int arr[] = {5, 3, 1, 7, 4, 9, 2, 8, 6};
    int size = sizeof(arr) / sizeof(arr[0]);

    // Sort array using bucket sort
    bucket_sort(arr, size);

    // Print sorted array
    for (int i = 0; i < size; i++) {
        printf("%d ", arr[i]);
    }

    printf("\n");

    return 0;
}