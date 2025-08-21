//GEMINI-pro DATASET v1.0 Category: Bucket Sort Implementation ; Style: expert-level
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_BUCKETS 10
#define MAX_ELEMENTS 100

typedef struct bucket_node {
    int value;
    struct bucket_node *next;
} bucket_node;

typedef struct bucket {
    bucket_node *head;
    bucket_node *tail;
} bucket;

void insert_bucket(bucket *b, int value) {
    bucket_node *new_node = malloc(sizeof(bucket_node));
    new_node->value = value;
    new_node->next = NULL;
    if (b->head == NULL) {
        b->head = new_node;
        b->tail = new_node;
    } else {
        b->tail->next = new_node;
        b->tail = new_node;
    }
}

void print_bucket(bucket *b) {
    bucket_node *curr = b->head;
    while (curr != NULL) {
        printf("%d ", curr->value);
        curr = curr->next;
    }
}

void bucket_sort(int *arr, int n) {
    bucket buckets[MAX_BUCKETS];
    for (int i = 0; i < MAX_BUCKETS; i++) {
        buckets[i].head = NULL;
        buckets[i].tail = NULL;
    }

    for (int i = 0; i < n; i++) {
        int bucket_index = arr[i] / (n / MAX_BUCKETS);
        insert_bucket(&buckets[bucket_index], arr[i]);
    }

    int index = 0;
    for (int i = 0; i < MAX_BUCKETS; i++) {
        bucket_node *curr = buckets[i].head;
        while (curr != NULL) {
            arr[index++] = curr->value;
            curr = curr->next;
        }
    }
}

int main() {
    int arr[] = {5, 3, 1, 9, 8, 2, 4, 7, 6};
    int n = sizeof(arr) / sizeof(arr[0]);

    bucket_sort(arr, n);

    for (int i = 0; i < n; i++) {
        printf("%d ", arr[i]);
    }

    printf("\n");

    return 0;
}