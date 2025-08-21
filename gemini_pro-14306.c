//GEMINI-pro DATASET v1.0 Category: Greedy Algorithms ; Style: multi-threaded
#include <stdio.h>
#include <stdlib.h>
#include <pthread.h>

#define NUM_THREADS 4
#define ARRAY_SIZE 1000000

int array[ARRAY_SIZE];
int result[ARRAY_SIZE];
pthread_mutex_t mutex;

void *greedy_algorithm(void *arg) {
    int start = (int)arg;
    int end = start + ARRAY_SIZE / NUM_THREADS;

    int max_value = 0;
    int max_index = 0;

    for (int i = start; i < end; i++) {
        if (array[i] > max_value) {
            max_value = array[i];
            max_index = i;
        }
    }

    pthread_mutex_lock(&mutex);
    result[max_index] = 1;
    pthread_mutex_unlock(&mutex);

    return NULL;
}

int main() {
    // Initialize the array with random values
    for (int i = 0; i < ARRAY_SIZE; i++) {
        array[i] = rand() % 1000;
    }

    // Initialize the mutex
    pthread_mutex_init(&mutex, NULL);

    // Create the threads
    pthread_t threads[NUM_THREADS];
    for (int i = 0; i < NUM_THREADS; i++) {
        pthread_create(&threads[i], NULL, greedy_algorithm, (void *)i);
    }

    // Join the threads
    for (int i = 0; i < NUM_THREADS; i++) {
        pthread_join(threads[i], NULL);
    }

    // Print the result
    for (int i = 0; i < ARRAY_SIZE; i++) {
        if (result[i]) {
            printf("%d ", array[i]);
        }
    }

    printf("\n");

    // Destroy the mutex
    pthread_mutex_destroy(&mutex);

    return 0;
}