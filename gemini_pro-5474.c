//GEMINI-pro DATASET v1.0 Category: Bucket Sort Implementation ; Style: multivariable
#include <stdio.h>
#include <stdlib.h>
#include <limits.h>

#define BUCKET_SIZE 10

typedef struct bucket_node {
    int value;
    struct bucket_node *next;
} bucket_node;

typedef struct bucket {
    bucket_node *head;
    bucket_node *tail;
} bucket;

void bucket_sort(int *arr, int n) {
    bucket buckets[BUCKET_SIZE];
    for (int i = 0; i < BUCKET_SIZE; i++) {
        buckets[i].head = buckets[i].tail = NULL;
    }

    int max = INT_MIN;
    int min = INT_MAX;
    for (int i = 0; i < n; i++) {
        if (arr[i] > max) max = arr[i];
        if (arr[i] < min) min = arr[i];
    }

    for (int i = 0; i < n; i++) {
        int bucket_index = (arr[i] - min) / (max - min) * (BUCKET_SIZE - 1);
        bucket_node *new_node = malloc(sizeof(bucket_node));
        new_node->value = arr[i];
        new_node->next = NULL;

        if (buckets[bucket_index].head == NULL) {
            buckets[bucket_index].head = buckets[bucket_index].tail = new_node;
        } else {
            buckets[bucket_index].tail->next = new_node;
            buckets[bucket_index].tail = new_node;
        }
    }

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
    int arr[] = {10, 20, 30, 40, 50, 60, 70, 80, 90, 100};
    int n = sizeof(arr) / sizeof(arr[0]);

    bucket_sort(arr, n);

    for (int i = 0; i < n; i++) {
        printf("%d ", arr[i]);
    }

    return 0;
}