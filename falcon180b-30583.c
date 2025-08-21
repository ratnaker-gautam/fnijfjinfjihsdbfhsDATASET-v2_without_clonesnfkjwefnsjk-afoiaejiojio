//Falcon-180B DATASET v1.0 Category: Arithmetic ; Style: asynchronous
#include <stdio.h>
#include <stdlib.h>
#include <time.h>
#include <pthread.h>

#define NUM_THREADS 5
#define MAX_NUMBERS 1000000
#define MAX_VALUE 1000

// Mutex for critical section
pthread_mutex_t mutex = PTHREAD_MUTEX_INITIALIZER;

void *sum_thread(void *arg) {
    int thread_num = *((int *) arg);
    int start_index = thread_num * (MAX_NUMBERS / NUM_THREADS);
    int end_index = (thread_num + 1) * (MAX_NUMBERS / NUM_THREADS) - 1;

    int sum = 0;
    for (int i = start_index; i <= end_index; i++) {
        // Lock mutex before entering critical section
        pthread_mutex_lock(&mutex);

        // Add current number to sum
        sum += i;

        // Unlock mutex after leaving critical section
        pthread_mutex_unlock(&mutex);
    }

    printf("Thread %d sum: %d\n", thread_num, sum);

    return NULL;
}

int main() {
    pthread_t threads[NUM_THREADS];
    int thread_nums[NUM_THREADS];

    // Initialize thread numbers
    for (int i = 0; i < NUM_THREADS; i++) {
        thread_nums[i] = i;
    }

    // Create threads
    for (int i = 0; i < NUM_THREADS; i++) {
        pthread_create(&threads[i], NULL, sum_thread, &thread_nums[i]);
    }

    // Join threads
    for (int i = 0; i < NUM_THREADS; i++) {
        pthread_join(threads[i], NULL);
    }

    return 0;
}