//GPT-4o-mini DATASET v1.0 Category: Bucket Sort Implementation ; Style: asynchronous
#include <stdio.h>
#include <stdlib.h>
#include <pthread.h>
#include <time.h>

#define NUM_BUCKETS 10
#define MAX_NUMBERS 100
#define MAX_VALUE 1000

typedef struct {
    int* bucket;
    int size;
} Bucket;

typedef struct {
    Bucket* buckets;
    int bucket_index;
} ThreadData;

void* sort_bucket(void* arg) {
    ThreadData* data = (ThreadData*)arg;
    Bucket* bucket = &data->buckets[data->bucket_index];
    
    // Simple insertion sort for the bucket
    for (int i = 1; i < bucket->size; i++) {
        int key = bucket->bucket[i];
        int j = i - 1;
        while (j >= 0 && bucket->bucket[j] > key) {
            bucket->bucket[j + 1] = bucket->bucket[j];
            j = j - 1;
        }
        bucket->bucket[j + 1] = key;
    }
    
    pthread_exit(NULL);
}

void bucket_sort(int* arr, int n) {
    // Create buckets
    Bucket buckets[NUM_BUCKETS];
    for (int i = 0; i < NUM_BUCKETS; i++) {
        buckets[i].bucket = (int*)malloc(MAX_NUMBERS * sizeof(int));
        buckets[i].size = 0;
    }

    // Distributing numbers into buckets
    for (int i = 0; i < n; i++) {
        int index = arr[i] * NUM_BUCKETS / (MAX_VALUE + 1);
        buckets[index].bucket[buckets[index].size++] = arr[i];
    }

    // Creating threads for each bucket
    pthread_t threads[NUM_BUCKETS];
    ThreadData thread_data[NUM_BUCKETS];
    
    for (int i = 0; i < NUM_BUCKETS; i++) {
        thread_data[i].buckets = buckets;
        thread_data[i].bucket_index = i;
        pthread_create(&threads[i], NULL, sort_bucket, (void*)&thread_data[i]);
    }

    // Waiting for all threads to finish
    for (int i = 0; i < NUM_BUCKETS; i++) {
        pthread_join(threads[i], NULL);
    }

    // Merging the buckets back to the original array
    int index = 0;
    for (int i = 0; i < NUM_BUCKETS; i++) {
        for (int j = 0; j < buckets[i].size; j++) {
            arr[index++] = buckets[i].bucket[j];
        }
        free(buckets[i].bucket); // Cleanup
    }
}

int main() {
    srand(time(NULL));
    int n = MAX_NUMBERS;
    int arr[MAX_NUMBERS];

    // Generating random input
    for (int i = 0; i < n; i++) {
        arr[i] = rand() % (MAX_VALUE + 1);
    }

    printf("Unsorted Array:\n");
    for (int i = 0; i < n; i++) {
        printf("%d ", arr[i]);
    }
    printf("\n");

    // Sorting
    bucket_sort(arr, n);

    // Output sorted array
    printf("Sorted Array:\n");
    for (int i = 0; i < n; i++) {
        printf("%d ", arr[i]);
    }
    printf("\n");

    return 0;
}