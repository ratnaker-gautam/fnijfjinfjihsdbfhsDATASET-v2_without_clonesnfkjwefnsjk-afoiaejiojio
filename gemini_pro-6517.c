//GEMINI-pro DATASET v1.0 Category: Bucket Sort Implementation ; Style: dynamic
#include <stdio.h>
#include <stdlib.h>

#define MAX_BUCKETS 10
#define MAX_VALUE 100

typedef struct {
    int value;
    struct node *next;
} node;

typedef struct {
    node *head;
    node *tail;
} bucket;

void insert_node(bucket *b, int value) {
    node *new_node = malloc(sizeof(node));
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
    node *current = b->head;

    while (current != NULL) {
        printf("%d ", current->value);
        current = current->next;
    }

    printf("\n");
}

void bucket_sort(int *array, int size) {
    bucket buckets[MAX_BUCKETS];

    for (int i = 0; i < MAX_BUCKETS; i++) {
        buckets[i].head = NULL;
        buckets[i].tail = NULL;
    }

    for (int i = 0; i < size; i++) {
        int bucket_index = array[i] / MAX_VALUE * MAX_BUCKETS;
        insert_node(&buckets[bucket_index], array[i]);
    }

    for (int i = 0; i < MAX_BUCKETS; i++) {
        node *current = buckets[i].head;

        while (current != NULL) {
            printf("%d ", current->value);
            current = current->next;
        }
    }

    printf("\n");
}

int main() {
    int array[] = {25, 10, 12, 22, 11, 13, 21, 20, 19, 18};
    int size = sizeof(array) / sizeof(array[0]);

    bucket_sort(array, size);

    return 0;
}