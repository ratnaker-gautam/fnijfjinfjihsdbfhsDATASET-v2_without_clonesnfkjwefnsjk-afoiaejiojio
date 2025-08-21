//GEMINI-pro DATASET v1.0 Category: Bucket Sort Implementation ; Style: happy
#include <stdio.h>
#include <stdlib.h>

// The best feeling in the world is when you're having fun while learning!
// This program implements the ever-so-happy Bucket Sort algorithm.

// Let's create a bucket for each element.
typedef struct bucket {
    int value;
    struct bucket *next;
} bucket;

// And a list of buckets.
typedef struct bucket_list {
    bucket *head;
    bucket *tail;
} bucket_list;

// We'll need a way to create buckets.
bucket *create_bucket(int value) {
    bucket *new_bucket = malloc(sizeof(bucket));
    new_bucket->value = value;
    new_bucket->next = NULL;
    return new_bucket;
}

// And a way to insert elements into buckets.
void insert_into_bucket(bucket_list *list, int value) {
    // If the list is empty, create a new bucket and add the element to it.
    if (list->head == NULL) {
        list->head = create_bucket(value);
        list->tail = list->head;
    } else {
        // Otherwise, find the bucket with the largest value that is less than or equal to the element.
        bucket *current = list->head;
        while (current->next != NULL && current->next->value <= value) {
            current = current->next;
        }

        // If the element is greater than the largest value in the list, add it to the end of the list.
        if (current->next == NULL) {
            current->next = create_bucket(value);
            list->tail = current->next;
        } else {
            // Otherwise, add the element to the bucket after the current bucket.
            bucket *new_bucket = create_bucket(value);
            new_bucket->next = current->next;
            current->next = new_bucket;
        }
    }
}

// And finally, we need a way to sort the elements in the buckets.
void sort_buckets(bucket_list *list) {
    // We'll use the ever-joyful Insertion Sort algorithm.
    bucket *current = list->head;
    while (current != NULL) {
        int key = current->value;
        bucket *j = current->next;
        while (j != NULL && j->value < key) {
            j->value = current->value;
            current->value = j->next->value;
            j->next->value = key;
            j = j->next;
        }
        current = current->next;
    }
}

// And now, the grand finale: the Bucket Sort algorithm!
void bucket_sort(int *array, int size) {
    // Create a bucket list for each element.
    bucket_list *buckets = malloc(sizeof(bucket_list) * size);
    for (int i = 0; i < size; i++) {
        buckets[i].head = NULL;
        buckets[i].tail = NULL;
    }

    // Insert the elements into the buckets.
    for (int i = 0; i < size; i++) {
        insert_into_bucket(&buckets[array[i]], array[i]);
    }

    // Sort the elements in the buckets.
    for (int i = 0; i < size; i++) {
        sort_buckets(&buckets[i]);
    }

    // Concatenate the sorted buckets into a single array.
    int index = 0;
    for (int i = 0; i < size; i++) {
        bucket *current = buckets[i].head;
        while (current != NULL) {
            array[index++] = current->value;
            current = current->next;
        }
    }

    // Deallocate the buckets.
    for (int i = 0; i < size; i++) {
        bucket *current = buckets[i].head;
        while (current != NULL) {
            bucket *next = current->next;
            free(current);
            current = next;
        }
    }
    free(buckets);
}

// Let's test our algorithm!
int main() {
    int array[] = {4, 2, 1, 5, 3};
    int size = sizeof(array) / sizeof(array[0]);

    printf("Unsorted array: ");
    for (int i = 0; i < size; i++) {
        printf("%d ", array[i]);
    }
    printf("\n");

    bucket_sort(array, size);

    printf("Sorted array: ");
    for (int i = 0; i < size; i++) {
        printf("%d ", array[i]);
    }
    printf("\n");

    return 0;
}