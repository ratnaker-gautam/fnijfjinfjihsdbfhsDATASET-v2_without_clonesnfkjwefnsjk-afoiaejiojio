//GEMINI-pro DATASET v1.0 Category: Bucket Sort Implementation ; Style: multi-threaded
#include <stdio.h>
#include <stdlib.h>
#include <pthread.h>
#define NUM_THREADS 4

// Declare the array to be sorted
int arr[100000];

// Declare the buckets
int buckets[NUM_THREADS][10000];

// Declare the mutexes
pthread_mutex_t mutexes[NUM_THREADS];

// Declare the thread function
void *thread_func(void *arg) {
    int thread_id = *(int *)arg;

    // Initialize the mutex
    pthread_mutex_init(&mutexes[thread_id], NULL);

    // Sort the elements in the bucket
    for (int i = 0; i < 10000; i++) {
        int bucket_index = buckets[thread_id][i];
        for (int j = i + 1; j < 10000; j++) {
            if (buckets[thread_id][j] < buckets[thread_id][i]) {
                int temp = buckets[thread_id][i];
                buckets[thread_id][i] = buckets[thread_id][j];
                buckets[thread_id][j] = temp;
            }
        }
    }

    // Lock the mutex
    pthread_mutex_lock(&mutexes[thread_id]);

    // Merge the sorted elements from the bucket into the original array
    for (int i = 0; i < 10000; i++) {
        arr[i] = buckets[thread_id][i];
    }

    // Unlock the mutex
    pthread_mutex_unlock(&mutexes[thread_id]);

    return NULL;
}

int main() {
    // Initialize the random number generator
    srand(time(NULL));

    // Generate the array to be sorted
    for (int i = 0; i < 100000; i++) {
        arr[i] = rand() % 100000;
    }

    // Create the threads
    pthread_t threads[NUM_THREADS];
    for (int i = 0; i < NUM_THREADS; i++) {
        int *thread_id = malloc(sizeof(int));
        *thread_id = i;
        pthread_create(&threads[i], NULL, thread_func, (void *)thread_id);
    }

    // Join the threads
    for (int i = 0; i < NUM_THREADS; i++) {
        pthread_join(threads[i], NULL);
    }

    // Print the sorted array
    for (int i = 0; i < 100000; i++) {
        printf("%d ", arr[i]);
    }

    printf("\n");

    return 0;
}