//GPT-4o-mini DATASET v1.0 Category: Searching algorithm ; Style: asynchronous
#include <stdio.h>
#include <stdlib.h>
#include <pthread.h>
#include <stdbool.h>
#include <time.h>

#define ARRAY_SIZE 10000
#define NUM_THREADS 4

int array[ARRAY_SIZE];
int target;
bool found = false;
pthread_mutex_t lock;

void* linear_search(void* arg) {
    int thread_id = *(int*)arg;
    int start_index = (ARRAY_SIZE / NUM_THREADS) * thread_id;
    int end_index = (thread_id == NUM_THREADS - 1) ? ARRAY_SIZE : start_index + (ARRAY_SIZE / NUM_THREADS);

    for (int i = start_index; i < end_index; i++) {
        if (array[i] == target) {
            pthread_mutex_lock(&lock);
            found = true;
            pthread_mutex_unlock(&lock);
            printf("Thread %d: Found target %d at index %d\n", thread_id, target, i);
            return NULL;
        }
        if (found) return NULL; // No need to continue searching once found
    }
    printf("Thread %d: Target %d not found in range (%d, %d)\n", thread_id, target, start_index, end_index);
    return NULL;
}

void fill_array() {
    srand(time(NULL));
    for (int i = 0; i < ARRAY_SIZE; i++) {
        array[i] = rand() % (ARRAY_SIZE * 2); // Fill with random numbers
    }
}

int main() {
    fill_array();
    
    printf("Enter target number to search for: ");
    scanf("%d", &target);

    pthread_t threads[NUM_THREADS];
    int thread_ids[NUM_THREADS];
    pthread_mutex_init(&lock, NULL);

    // Create threads
    for (int i = 0; i < NUM_THREADS; i++) {
        thread_ids[i] = i;
        if (pthread_create(&threads[i], NULL, linear_search, &thread_ids[i]) != 0) {
            fprintf(stderr, "Error creating thread %d\n", i);
            return 1;
        }
    }

    // Join threads
    for (int i = 0; i < NUM_THREADS; i++) {
        pthread_join(threads[i], NULL);
    }

    if (!found) {
        printf("Target %d was not found in the array.\n", target);
    }

    pthread_mutex_destroy(&lock);
    return 0;
}