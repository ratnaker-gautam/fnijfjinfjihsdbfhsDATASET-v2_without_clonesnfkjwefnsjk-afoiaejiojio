//Falcon-180B DATASET v1.0 Category: Benchmarking ; Style: multiplayer
#include <stdio.h>
#include <stdlib.h>
#include <time.h>
#include <pthread.h>

#define NUM_THREADS 4
#define NUM_ROUNDS 10

// shared data
int shared_data = 0;

// mutex lock
pthread_mutex_t mutex = PTHREAD_MUTEX_INITIALIZER;

// round robin token
int token = 1;

// function to be executed by each thread
void *runner(void *arg) {
    int id = *(int *) arg;
    int sum = 0;

    for (int i = 0; i < NUM_ROUNDS; i++) {
        // acquire mutex lock
        pthread_mutex_lock(&mutex);

        // wait for token
        while (token!= id) {
            pthread_mutex_unlock(&mutex);
            usleep(100);
            pthread_mutex_lock(&mutex);
        }

        // update shared data
        shared_data += id;

        // release token
        token = (token + 1) % NUM_THREADS;

        // release mutex lock
        pthread_mutex_unlock(&mutex);

        // usleep for 1 millisecond
        usleep(1000);
    }

    return NULL;
}

int main() {
    pthread_t threads[NUM_THREADS];
    int ids[NUM_THREADS] = {1, 2, 3, 4};

    // create threads
    for (int i = 0; i < NUM_THREADS; i++) {
        pthread_create(&threads[i], NULL, runner, &ids[i]);
    }

    // join threads
    for (int i = 0; i < NUM_THREADS; i++) {
        pthread_join(threads[i], NULL);
    }

    printf("Final shared data: %d\n", shared_data);

    return 0;
}