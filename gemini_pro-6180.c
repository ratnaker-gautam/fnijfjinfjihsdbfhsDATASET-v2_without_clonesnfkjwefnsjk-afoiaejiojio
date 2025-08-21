//GEMINI-pro DATASET v1.0 Category: Bucket Sort Implementation ; Style: Cyberpunk
#include <stdio.h>
#include <stdlib.h>

// Define the cyberpunk-themed data structures.
typedef struct node {
    int data;
    struct node *next;
} node_t;

typedef struct bucket {
    node_t *head;
    node_t *tail;
} bucket_t;

// Define the cyberpunk-themed functions.
void insert_node(bucket_t *bucket, int data) {
    node_t *new_node = malloc(sizeof(node_t));
    new_node->data = data;
    new_node->next = NULL;

    if (bucket->head == NULL) {
        bucket->head = new_node;
        bucket->tail = new_node;
    } else {
        bucket->tail->next = new_node;
        bucket->tail = new_node;
    }
}

void bucket_sort(int *array, int size) {
    // Create the buckets.
    bucket_t *buckets[size];
    for (int i = 0; i < size; i++) {
        buckets[i] = malloc(sizeof(bucket_t));
        buckets[i]->head = NULL;
        buckets[i]->tail = NULL;
    }

    // Insert the elements into the buckets.
    for (int i = 0; i < size; i++) {
        insert_node(buckets[array[i]], array[i]);
    }

    // Merge the buckets back into the array.
    int index = 0;
    for (int i = 0; i < size; i++) {
        node_t *current_node = buckets[i]->head;
        while (current_node != NULL) {
            array[index++] = current_node->data;
            current_node = current_node->next;
        }
    }

    // Free the buckets.
    for (int i = 0; i < size; i++) {
        free(buckets[i]);
    }
}

// Define the main function.
int main() {
    // Generate a random array of numbers.
    int size = 100;
    int array[size];
    for (int i = 0; i < size; i++) {
        array[i] = rand() % 100;
    }

    // Sort the array using bucket sort.
    bucket_sort(array, size);

    // Print the sorted array.
    printf("Sorted array: [");
    for (int i = 0; i < size; i++) {
        printf("%d, ", array[i]);
    }
    printf("]\n");

    return 0;
}