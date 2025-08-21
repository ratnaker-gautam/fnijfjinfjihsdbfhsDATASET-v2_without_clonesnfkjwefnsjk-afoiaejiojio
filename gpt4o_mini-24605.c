//GPT-4o-mini DATASET v1.0 Category: Bucket Sort Implementation ; Style: multi-threaded
#include <stdio.h>
#include <stdlib.h>
#include <pthread.h>
#include <time.h>

#define NUM_BUCKETS 10
#define ARRAY_SIZE 100
#define THREAD_COUNT 5

// Bucket structure
typedef struct {
    int *array;
    int size;
} Bucket;

// Global variables
Bucket buckets[NUM_BUCKETS];
pthread_mutex_t mutex[NUM_BUCKETS];

// Function to assign numbers to buckets
void* bucketAssign(void* arg) {
    int *arr = (int*)arg;
    for (int i = 0; i < ARRAY_SIZE; i++) {
        int bucketIndex = arr[i] * NUM_BUCKETS / 100; // Simple mapping to a bucket
        if (bucketIndex >= NUM_BUCKETS) {
            bucketIndex = NUM_BUCKETS - 1; // Ensure the index is within bounds
        }
        pthread_mutex_lock(&mutex[bucketIndex]);
        buckets[bucketIndex].array[buckets[bucketIndex].size++] = arr[i];
        pthread_mutex_unlock(&mutex[bucketIndex]);
    }
    return NULL;
}

// Function to sort each bucket
void* bucketSort(void* arg) {
    Bucket* bucket = (Bucket*)arg;
    for (int i = 0; i < bucket->size - 1; i++) {
        for (int j = 0; j < bucket->size - i - 1; j++) {
            if (bucket->array[j] > bucket->array[j + 1]) {
                // Swap
                int temp = bucket->array[j];
                bucket->array[j] = bucket->array[j + 1];
                bucket->array[j + 1] = temp;
            }
        }
    }
    return NULL;
}

// Function to merge sorted buckets
void mergeBuckets(int *result) {
    int index = 0;
    for (int i = 0; i < NUM_BUCKETS; i++) {
        for (int j = 0; j < buckets[i].size; j++) {
            result[index++] = buckets[i].array[j];
        }
    }
}

// Main function
int main() {
    srand(time(NULL));
    int arr[ARRAY_SIZE];

    // Generate random numbers
    for (int i = 0; i < ARRAY_SIZE; i++) {
        arr[i] = rand() % 100; // Range between 0 to 99
    }

    // Initialize buckets and mutexes
    for (int i = 0; i < NUM_BUCKETS; i++) {
        buckets[i].array = (int*)malloc(ARRAY_SIZE * sizeof(int));
        buckets[i].size = 0;
        pthread_mutex_init(&mutex[i], NULL);
    }

    // Create threads to assign numbers to buckets
    pthread_t assignThread;
    pthread_create(&assignThread, NULL, bucketAssign, arr);
    pthread_join(assignThread, NULL);

    // Create threads to sort each bucket
    pthread_t sortThreads[NUM_BUCKETS];
    for (int i = 0; i < NUM_BUCKETS; i++) {
        pthread_create(&sortThreads[i], NULL, bucketSort, (void*)&buckets[i]);
    }
    for (int i = 0; i < NUM_BUCKETS; i++) {
        pthread_join(sortThreads[i], NULL);
    }

    // Merge sorted buckets into result array
    int *sortedArray = (int*)malloc(ARRAY_SIZE * sizeof(int));
    mergeBuckets(sortedArray);

    // Print sorted array
    printf("Sorted Array:\n");
    for (int i = 0; i < ARRAY_SIZE; i++) {
        printf("%d ", sortedArray[i]);
    }
    printf("\n");

    // Cleanup
    for (int i = 0; i < NUM_BUCKETS; i++) {
        free(buckets[i].array);
        pthread_mutex_destroy(&mutex[i]);
    }
    free(sortedArray);
    return 0;
}