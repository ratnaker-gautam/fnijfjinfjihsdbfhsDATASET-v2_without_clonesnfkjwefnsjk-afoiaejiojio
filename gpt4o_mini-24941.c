//GPT-4o-mini DATASET v1.0 Category: Bucket Sort Implementation ; Style: multi-threaded
#include <stdio.h>
#include <stdlib.h>
#include <pthread.h>
#include <string.h>

#define NUM_BUCKETS 10
#define MAX_SIZE 100
#define NUM_THREADS 5

typedef struct {
    int *array;
    int size;
} Bucket;

typedef struct {
    Bucket *buckets;
    int start_index;
    int end_index;
} ThreadData;

// Function to initialize buckets
void init_buckets(Bucket *buckets) {
    for (int i = 0; i < NUM_BUCKETS; i++) {
        buckets[i].array = (int *)malloc(MAX_SIZE * sizeof(int));
        buckets[i].size = 0;
    }
}

// Function to free buckets
void free_buckets(Bucket *buckets) {
    for (int i = 0; i < NUM_BUCKETS; i++) {
        free(buckets[i].array);
    }
}

// Function to sort an individual bucket
void *bucket_sort(void *arg) {
    ThreadData *data = (ThreadData *)arg;
    Bucket *buckets = data->buckets;

    for (int i = data->start_index; i <= data->end_index; i++) {
        // Sort the current bucket using insertion sort
        for (int j = 0; j < buckets[i].size; j++) {
            int key = buckets[i].array[j];
            int k = j - 1;
            while (k >= 0 && buckets[i].array[k] > key) {
                buckets[i].array[k + 1] = buckets[i].array[k];
                k = k - 1;
            }
            buckets[i].array[k + 1] = key;
        }
    }

    return NULL;
}

// Function to perform bucket sort
void bucket_sort_main(int *array, int n) {
    Bucket buckets[NUM_BUCKETS];
    init_buckets(buckets);

    // Assign elements to buckets
    for (int i = 0; i < n; i++) {
        int bucket_index = (array[i] * NUM_BUCKETS) / 100; // Assuming numbers are in the range 0-100
        if (bucket_index >= NUM_BUCKETS) {
            bucket_index = NUM_BUCKETS - 1;
        }
        buckets[bucket_index].array[buckets[bucket_index].size++] = array[i];
    }

    // Create threads for sorting buckets
    pthread_t threads[NUM_THREADS];
    ThreadData thread_data[NUM_THREADS];
    int buckets_per_thread = NUM_BUCKETS / NUM_THREADS;

    for (int i = 0; i < NUM_THREADS; i++) {
        thread_data[i].buckets = buckets;
        thread_data[i].start_index = i * buckets_per_thread;
        thread_data[i].end_index = (i == NUM_THREADS - 1) ? (NUM_BUCKETS - 1) : ((i + 1) * buckets_per_thread - 1);
        pthread_create(&threads[i], NULL, bucket_sort, &thread_data[i]);
    }

    // Join threads
    for (int i = 0; i < NUM_THREADS; i++) {
        pthread_join(threads[i], NULL);
    }

    // Merge sorted buckets
    int index = 0;
    for (int i = 0; i < NUM_BUCKETS; i++) {
        for (int j = 0; j < buckets[i].size; j++) {
            array[index++] = buckets[i].array[j];
        }
    }

    free_buckets(buckets);
}

// Main function
int main() {
    int array[] = {34, 23, 12, 54, 77, 51, 92, 3, 8, 90, 13, 45};
    int n = sizeof(array) / sizeof(array[0]);

    printf("Original array: ");
    for (int i = 0; i < n; i++) {
        printf("%d ", array[i]);
    }
    printf("\n");

    bucket_sort_main(array, n);

    printf("Sorted array: ");
    for (int i = 0; i < n; i++) {
        printf("%d ", array[i]);
    }
    printf("\n");

    return 0;
}