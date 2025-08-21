//GPT-4o-mini DATASET v1.0 Category: Bucket Sort Implementation ; Style: distributed
#include <stdio.h>
#include <stdlib.h>
#include <pthread.h>
#include <string.h>

#define NUM_BUCKETS 10
#define ARRAY_SIZE 100
#define BUCKET_SIZE 10

int input_array[ARRAY_SIZE];
int buckets[NUM_BUCKETS][BUCKET_SIZE];
int bucket_counts[NUM_BUCKETS] = {0};  
pthread_mutex_t bucket_locks[NUM_BUCKETS];

void* bucket_sort(void* arg) {
    int thread_id = *(int*)arg;

    for (int i = thread_id; i < ARRAY_SIZE; i += NUM_BUCKETS) {
        int value = input_array[i];
        int bucket_index = value / (ARRAY_SIZE / NUM_BUCKETS);

        if (bucket_index >= NUM_BUCKETS) {
            bucket_index = NUM_BUCKETS - 1; // Handling max value
        }

        pthread_mutex_lock(&bucket_locks[bucket_index]);
        
        if (bucket_counts[bucket_index] < BUCKET_SIZE) {
            buckets[bucket_index][bucket_counts[bucket_index]++] = value;
        }
        
        pthread_mutex_unlock(&bucket_locks[bucket_index]);
    }
    return NULL;
}

void sort_buckets() {
    for (int i = 0; i < NUM_BUCKETS; i++) {
        int n = bucket_counts[i];

        // Simple insertion sort for each bucket
        for (int j = 1; j < n; j++) {
            int key = buckets[i][j];
            int k = j - 1;

            while (k >= 0 && buckets[i][k] > key) {
                buckets[i][k + 1] = buckets[i][k];
                k--;
            }
            buckets[i][k + 1] = key;
        }
    }
}

void merge_sorted_buckets(int* sorted_array) {
    int index = 0;

    for (int i = 0; i < NUM_BUCKETS; i++) {
        for (int j = 0; j < bucket_counts[i]; j++) {
            sorted_array[index++] = buckets[i][j];
        }
    }
}

int main() {
    srand(time(0));
    
    // Initialize buckets and locks
    for (int i = 0; i < NUM_BUCKETS; i++) {
        bucket_counts[i] = 0;
        pthread_mutex_init(&bucket_locks[i], NULL);
    }

    // Generate random input array
    for (int i = 0; i < ARRAY_SIZE; i++) {
        input_array[i] = rand() % ARRAY_SIZE;
    }

    // Print unsorted array
    printf("Unsorted array:\n");
    for (int i = 0; i < ARRAY_SIZE; i++) {
        printf("%d ", input_array[i]);
    }
    printf("\n");

    // Create threads for bucket sort
    pthread_t threads[NUM_BUCKETS];
    int thread_ids[NUM_BUCKETS];

    for (int i = 0; i < NUM_BUCKETS; i++) {
        thread_ids[i] = i;
        pthread_create(&threads[i], NULL, bucket_sort, (void*)&thread_ids[i]);
    }

    // Wait for all threads to finish
    for (int i = 0; i < NUM_BUCKETS; i++) {
        pthread_join(threads[i], NULL);
    }

    // Sort the individual buckets
    sort_buckets();

    // Merge sorted buckets into a single sorted array
    int sorted_array[ARRAY_SIZE];
    merge_sorted_buckets(sorted_array);

    // Print sorted array
    printf("Sorted array:\n");
    for (int i = 0; i < ARRAY_SIZE; i++) {
        printf("%d ", sorted_array[i]);
    }
    printf("\n");

    // Cleanup
    for (int i = 0; i < NUM_BUCKETS; i++) {
        pthread_mutex_destroy(&bucket_locks[i]);
    }

    return 0;
}