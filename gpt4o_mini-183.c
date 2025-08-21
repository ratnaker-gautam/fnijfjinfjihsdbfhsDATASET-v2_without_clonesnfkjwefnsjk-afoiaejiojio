//GPT-4o-mini DATASET v1.0 Category: Bucket Sort Implementation ; Style: distributed
#include <stdio.h>
#include <stdlib.h>
#include <pthread.h>
#include <string.h>

#define NUM_BUCKETS 10 // Number of buckets for sorting
#define MAX_NUM 1000   // Max number value to sort
#define ARRAY_SIZE 100 // Number of elements to be sorted

typedef struct {
    int *bucket;
    int size;
} Bucket;

Bucket buckets[NUM_BUCKETS];
pthread_mutex_t mutex = PTHREAD_MUTEX_INITIALIZER;

// Function to initialize the buckets
void initialize_buckets() {
    for (int i = 0; i < NUM_BUCKETS; i++) {
        buckets[i].bucket = (int *)malloc(ARRAY_SIZE * sizeof(int));
        buckets[i].size = 0;
    }
}

// Function to add elements to the appropriate bucket
void *add_to_bucket(void *arg) {
    int num = *((int *)arg);
    int bucket_index = (num * NUM_BUCKETS) / (MAX_NUM + 1);
    if (bucket_index >= NUM_BUCKETS) {
        bucket_index = NUM_BUCKETS - 1;
    }

    pthread_mutex_lock(&mutex);
    buckets[bucket_index].bucket[buckets[bucket_index].size++] = num;
    pthread_mutex_unlock(&mutex);

    return NULL;
}

// Function to compare two integers - used for sorting
int compare(const void *a, const void *b) {
    return (*(int *)a - *(int *)b);
}

// Function to sort each bucket
void *sort_bucket(void *bucket_arg) {
    Bucket *b = (Bucket *)bucket_arg;
    qsort(b->bucket, b->size, sizeof(int), compare);
    return NULL;
}

// Function to print the sorted array
void print_sorted_array(int *arr, int size) {
    for (int i = 0; i < size; i++) {
        printf("%d ", arr[i]);
    }
    printf("\n");
}

// Main function for Bucket Sort
int main() {
    int arr[ARRAY_SIZE];
    pthread_t threads[ARRAY_SIZE];
    pthread_t sort_threads[NUM_BUCKETS];

    // Initialize random seed and fill the array with random numbers
    srand(time(NULL));
    for (int i = 0; i < ARRAY_SIZE; i++) {
        arr[i] = rand() % MAX_NUM;
    }

    // Initialize buckets
    initialize_buckets();

    // Step 1: Distributing the elements into buckets
    for (int i = 0; i < ARRAY_SIZE; i++) {
        pthread_create(&threads[i], NULL, add_to_bucket, (void *)&arr[i]);
    }

    // Wait for all threads to finish adding to buckets
    for (int i = 0; i < ARRAY_SIZE; i++) {
        pthread_join(threads[i], NULL);
    }

    // Step 2: Sorting each bucket
    for (int i = 0; i < NUM_BUCKETS; i++) {
        if (buckets[i].size > 0) {
            pthread_create(&sort_threads[i], NULL, sort_bucket, (void *)&buckets[i]);
        }
    }

    // Wait for all sorting threads to finish
    for (int i = 0; i < NUM_BUCKETS; i++) {
        if (buckets[i].size > 0) {
            pthread_join(sort_threads[i], NULL);
        }
    }

    // Step 3: Merging the sorted buckets into a single array
    int sorted_index = 0;
    for (int i = 0; i < NUM_BUCKETS; i++) {
        for (int j = 0; j < buckets[i].size; j++) {
            arr[sorted_index++] = buckets[i].bucket[j];
        }
        free(buckets[i].bucket);
    }

    // Print the sorted array
    printf("Sorted array:\n");
    print_sorted_array(arr, ARRAY_SIZE);

    return 0;
}