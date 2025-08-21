//Falcon-180B DATASET v1.0 Category: Threading Library Implementation ; Style: multiplayer
#include <stdio.h>
#include <stdlib.h>
#include <pthread.h>

#define NUM_THREADS 4
#define NUM_ROUNDS 10

int shared_data[NUM_ROUNDS];
pthread_mutex_t mutex;

void *thread_func(void *arg) {
    int thread_id = *(int *) arg;
    int round;

    for (round = 0; round < NUM_ROUNDS; round++) {
        pthread_mutex_lock(&mutex);
        shared_data[round] += thread_id;
        printf("Thread %d added %d to shared data in round %d\n", thread_id, thread_id, round);
        pthread_mutex_unlock(&mutex);
        usleep(100000); // Sleep for a short time to simulate work
    }

    return NULL;
}

int main() {
    pthread_t threads[NUM_THREADS];
    int thread_ids[NUM_THREADS];
    int i;

    // Initialize mutex
    pthread_mutex_init(&mutex, NULL);

    // Create threads
    for (i = 0; i < NUM_THREADS; i++) {
        thread_ids[i] = i;
        pthread_create(&threads[i], NULL, thread_func, &thread_ids[i]);
    }

    // Join threads
    for (i = 0; i < NUM_THREADS; i++) {
        pthread_join(threads[i], NULL);
    }

    // Print final shared data
    printf("\nFinal shared data:\n");
    for (i = 0; i < NUM_ROUNDS; i++) {
        printf("%d ", shared_data[i]);
    }
    printf("\n");

    // Destroy mutex
    pthread_mutex_destroy(&mutex);

    return 0;
}