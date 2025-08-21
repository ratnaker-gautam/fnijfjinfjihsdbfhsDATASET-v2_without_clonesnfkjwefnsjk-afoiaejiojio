//GEMINI-pro DATASET v1.0 Category: Bucket Sort Implementation ; Style: ephemeral
#include <stdio.h>
#include <stdlib.h>

typedef struct node {
    int x;
    struct node *next;
} node_t;

typedef struct bucket {
    node_t *head;
    node_t *tail;
    int n;
} bucket_t;

void init_bucket(bucket_t *b) {
    b->head = NULL;
    b->tail = NULL;
    b->n = 0;
}

void insert_bucket(bucket_t *b, int x) {
    node_t *new_node = (node_t *)malloc(sizeof(node_t));
    new_node->x = x;
    new_node->next = NULL;
    if (b->head == NULL) {
        b->head = new_node;
        b->tail = new_node;
    } else {
        b->tail->next = new_node;
        b->tail = new_node;
    }
    b->n++;
}

void print_bucket(bucket_t *b) {
    node_t *curr = b->head;
    while (curr != NULL) {
        printf("%d ", curr->x);
        curr = curr->next;
    }
    printf("\n");
}

void bucket_sort(int *arr, int n) {
    int max = arr[0];
    int min = arr[0];
    for (int i = 1; i < n; i++) {
        if (arr[i] > max) {
            max = arr[i];
        }
        if (arr[i] < min) {
            min = arr[i];
        }
    }

    bucket_t *buckets = (bucket_t *)malloc((max - min + 1) * sizeof(bucket_t));
    for (int i = 0; i < (max - min + 1); i++) {
        init_bucket(&buckets[i]);
    }

    for (int i = 0; i < n; i++) {
        insert_bucket(&buckets[arr[i] - min], arr[i]);
    }

    int index = 0;
    for (int i = 0; i < (max - min + 1); i++) {
        node_t *curr = buckets[i].head;
        while (curr != NULL) {
            arr[index++] = curr->x;
            curr = curr->next;
        }
    }

    for (int i = 0; i < (max - min + 1); i++) {
        free(buckets[i].head);
    }
    free(buckets);
}

int main() {
    int arr[] = {9, 8, 7, 6, 5, 4, 3, 2, 1};
    int n = sizeof(arr) / sizeof(arr[0]);

    printf("Unsorted array:\n");
    for (int i = 0; i < n; i++) {
        printf("%d ", arr[i]);
    }
    printf("\n\n");

    bucket_sort(arr, n);

    printf("Sorted array:\n");
    for (int i = 0; i < n; i++) {
        printf("%d ", arr[i]);
    }
    printf("\n");

    return 0;
}