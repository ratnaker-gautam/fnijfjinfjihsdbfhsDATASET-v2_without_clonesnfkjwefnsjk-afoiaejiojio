//Falcon-180B DATASET v1.0 Category: Benchmarking ; Style: multiplayer
#include <stdio.h>
#include <stdlib.h>
#include <time.h>
#include <string.h>
#include <stdarg.h>
#include <stdbool.h>
#include <pthread.h>
#include <semaphore.h>
#include <sys/time.h>
#include <math.h>

#define NUM_THREADS 4
#define NUM_OPERATIONS 1000000
#define NUM_ITERATIONS 10

int shared_data = 0;
pthread_mutex_t mutex;

void *runner(void *arg) {
    int id = *(int *) arg;
    int start = id * NUM_OPERATIONS / NUM_THREADS;
    int end = (id + 1) * NUM_OPERATIONS / NUM_THREADS;

    for (int i = start; i < end; i++) {
        pthread_mutex_lock(&mutex);
        shared_data += i;
        pthread_mutex_unlock(&mutex);
    }

    return NULL;
}

int main() {
    pthread_t threads[NUM_THREADS];
    int ids[NUM_THREADS];

    pthread_mutex_init(&mutex, NULL);

    for (int i = 0; i < NUM_THREADS; i++) {
        ids[i] = i;
        pthread_create(&threads[i], NULL, runner, &ids[i]);
    }

    for (int i = 0; i < NUM_THREADS; i++) {
        pthread_join(threads[i], NULL);
    }

    printf("Shared data: %d\n", shared_data);

    return 0;
}