//Falcon-180B DATASET v1.0 Category: Bitwise operations ; Style: asynchronous
#include <stdio.h>
#include <stdlib.h>
#include <stdbool.h>
#include <stdint.h>
#include <pthread.h>
#include <semaphore.h>

#define NUM_THREADS 5
#define NUM_OPERATIONS 1000000

typedef struct {
    int id;
    int start_index;
    int end_index;
} thread_data_t;

void *bitwise_thread(void *arg) {
    thread_data_t *data = (thread_data_t *) arg;
    int start_index = data->start_index;
    int end_index = data->end_index;
    int i;
    for (i = start_index; i < end_index; i++) {
        // Perform some bitwise operations here
        int num1 = rand() % 256;
        int num2 = rand() % 256;
        int result = num1 & num2;
        printf("Thread %d performed bitwise AND operation on %d and %d and got %d\n", data->id, num1, num2, result);
    }
    return NULL;
}

int main() {
    pthread_t threads[NUM_THREADS];
    thread_data_t data[NUM_THREADS];
    int i;
    sem_t sem;

    // Initialize semaphore
    sem_init(&sem, 0, 0);

    // Create threads
    for (i = 0; i < NUM_THREADS; i++) {
        data[i].id = i + 1;
        data[i].start_index = i * (NUM_OPERATIONS / NUM_THREADS);
        data[i].end_index = (i + 1) * (NUM_OPERATIONS / NUM_THREADS) - 1;
        pthread_create(&threads[i], NULL, bitwise_thread, &data[i]);
    }

    // Wait for all threads to finish
    for (i = 0; i < NUM_THREADS; i++) {
        pthread_join(threads[i], NULL);
    }

    // Destroy semaphore
    sem_destroy(&sem);

    return 0;
}