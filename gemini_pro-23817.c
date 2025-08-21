//GEMINI-pro DATASET v1.0 Category: Bucket Sort Implementation ; Style: multivariable
#include <stdio.h>
#include <stdlib.h>

// Define the maximum number of elements in the input array
#define MAX_ELEMENTS 100

// Define the maximum number of buckets
#define MAX_BUCKETS 10

// Define the data structure for a bucket
typedef struct bucket {
    int *elements;
    int size;
} bucket;

// Define the function to create a bucket
bucket *create_bucket() {
    bucket *b = (bucket *)malloc(sizeof(bucket));
    b->elements = (int *)malloc(sizeof(int) * MAX_ELEMENTS);
    b->size = 0;
    return b;
}

// Define the function to add an element to a bucket
void add_element_to_bucket(bucket *b, int element) {
    b->elements[b->size] = element;
    b->size++;
}

// Define the function to sort a bucket
void sort_bucket(bucket *b) {
    for (int i = 0; i < b->size - 1; i++) {
        for (int j = i + 1; j < b->size; j++) {
            if (b->elements[i] > b->elements[j]) {
                int temp = b->elements[i];
                b->elements[i] = b->elements[j];
                b->elements[j] = temp;
            }
        }
    }
}

// Define the function to perform bucket sort
void bucket_sort(int *input, int size) {
    // Create an array of buckets
    bucket *buckets[MAX_BUCKETS];
    for (int i = 0; i < MAX_BUCKETS; i++) {
        buckets[i] = create_bucket();
    }

    // Distribute the elements into the buckets
    for (int i = 0; i < size; i++) {
        int bucket_index = input[i] / MAX_BUCKETS;
        add_element_to_bucket(buckets[bucket_index], input[i]);
    }

    // Sort the elements in each bucket
    for (int i = 0; i < MAX_BUCKETS; i++) {
        sort_bucket(buckets[i]);
    }

    // Concatenate the sorted elements from the buckets
    int index = 0;
    for (int i = 0; i < MAX_BUCKETS; i++) {
        for (int j = 0; j < buckets[i]->size; j++) {
            input[index] = buckets[i]->elements[j];
            index++;
        }
    }

    // Free the memory allocated for the buckets
    for (int i = 0; i < MAX_BUCKETS; i++) {
        free(buckets[i]->elements);
        free(buckets[i]);
    }
}

// Define the function to print the array
void print_array(int *array, int size) {
    for (int i = 0; i < size; i++) {
        printf("%d ", array[i]);
    }
    printf("\n");
}

// Define the main function
int main() {
    // Generate a random input array
    int input[MAX_ELEMENTS];
    for (int i = 0; i < MAX_ELEMENTS; i++) {
        input[i] = rand() % 1000;
    }

    // Print the unsorted input array
    printf("Unsorted array: ");
    print_array(input, MAX_ELEMENTS);

    // Perform bucket sort on the input array
    bucket_sort(input, MAX_ELEMENTS);

    // Print the sorted array
    printf("Sorted array: ");
    print_array(input, MAX_ELEMENTS);

    return 0;
}