//GEMINI-pro DATASET v1.0 Category: Bucket Sort Implementation ; Style: Alan Turing
#include <stdio.h>
#include <stdlib.h>

#define BUCKET_COUNT 10
#define MAX_VALUE 100

typedef struct node {
    int value;
    struct node *next;
} node_t;

typedef struct bucket {
    node_t *head;
    node_t *tail;
} bucket_t;

void insert_into_bucket(bucket_t *bucket, int value) {
    node_t *new_node = malloc(sizeof(node_t));
    new_node->value = value;
    new_node->next = NULL;

    if (bucket->head == NULL) {
        bucket->head = new_node;
        bucket->tail = new_node;
    } else {
        bucket->tail->next = new_node;
        bucket->tail = new_node;
    }
}

void sort(int *array, int size) {
    bucket_t buckets[BUCKET_COUNT];
    
    for (int i = 0; i < BUCKET_COUNT; i++) {
        buckets[i].head = NULL;
        buckets[i].tail = NULL;
    }

    for (int i = 0; i < size; i++) {
        int bucket_index = array[i] * (BUCKET_COUNT - 1) / MAX_VALUE;
        insert_into_bucket(&buckets[bucket_index], array[i]);
    }

    int index = 0;
    node_t *current_node;
    for (int i = 0; i < BUCKET_COUNT; i++) {
        current_node = buckets[i].head;
        
        while (current_node != NULL) {
            array[index++] = current_node->value;
            current_node = current_node->next;
        }
    }

    free(buckets);
}

void print_array(int *array, int size) {
    for (int i = 0; i < size; i++) {
        printf("%d ", array[i]);
    }
    
    printf("\n");
}

int main() {
    int array[] = {23, 45, 12, 67, 34, 89, 21, 56, 10, 78};
    int size = sizeof(array) / sizeof(array[0]);

    printf("Unsorted array:\n");
    print_array(array, size);

    sort(array, size);

    printf("Sorted array:\n");
    print_array(array, size);

    return 0;
}