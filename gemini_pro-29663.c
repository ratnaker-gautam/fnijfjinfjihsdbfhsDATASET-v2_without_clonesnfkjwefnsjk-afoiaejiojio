//GEMINI-pro DATASET v1.0 Category: Bucket Sort Implementation ; Style: thoughtful
#include <stdlib.h>
#include <stdio.h>

// Create a node for the linked list.
struct node {
    int value;
    struct node *next;
};

// Create a bucket for the bucket sort.
struct bucket {
    struct node *head;
    struct node *tail;
};

// Create a bucket sort function.
void bucket_sort(int *array, int size) {
    // Create an array of buckets.
    struct bucket buckets[size];

    // Initialize the buckets.
    for (int i = 0; i < size; i++) {
        buckets[i].head = NULL;
        buckets[i].tail = NULL;
    }

    // Distribute the elements into the buckets.
    for (int i = 0; i < size; i++) {
        int bucket_index = array[i] / size;
        struct node *new_node = (struct node *)malloc(sizeof(struct node));
        new_node->value = array[i];
        new_node->next = NULL;

        if (buckets[bucket_index].head == NULL) {
            buckets[bucket_index].head = new_node;
            buckets[bucket_index].tail = new_node;
        } else {
            buckets[bucket_index].tail->next = new_node;
            buckets[bucket_index].tail = new_node;
        }
    }

    // Sort the elements in each bucket.
    for (int i = 0; i < size; i++) {
        struct node *current = buckets[i].head;
        struct node *previous = NULL;

        while (current != NULL) {
            struct node *next = current->next;

            if (previous == NULL || current->value >= previous->value) {
                previous = current;
                current = next;
            } else {
                if (previous == buckets[i].head) {
                    buckets[i].head = current;
                } else {
                    previous->next = current;
                }

                struct node *temp = current->next;
                current->next = previous;
                previous = current;
                current = temp;
            }
        }

        buckets[i].tail = previous;
    }

    // Concatenate the sorted buckets into the original array.
    int index = 0;
    for (int i = 0; i < size; i++) {
        struct node *current = buckets[i].head;

        while (current != NULL) {
            array[index++] = current->value;
            current = current->next;
        }
    }
}

// Print the array.
void print_array(int *array, int size) {
    for (int i = 0; i < size; i++) {
        printf("%d ", array[i]);
    }

    printf("\n");
}

// Main function.
int main() {
    // Create an array of numbers.
    int numbers[] = {5, 3, 1, 7, 4, 9, 2, 8, 6};
    int size = sizeof(numbers) / sizeof(numbers[0]);

    // Sort the array using bucket sort.
    bucket_sort(numbers, size);

    // Print the sorted array.
    print_array(numbers, size);

    return 0;
}