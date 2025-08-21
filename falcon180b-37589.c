//Falcon-180B DATASET v1.0 Category: Benchmarking ; Style: multiplayer
#include <stdio.h>
#include <stdlib.h>
#include <time.h>
#include <pthread.h>

#define NUM_THREADS 4
#define NUM_SHARED_VARS 3
#define NUM_ITERATIONS 1000000

int shared_vars[NUM_SHARED_VARS];
pthread_mutex_t mutex = PTHREAD_MUTEX_INITIALIZER;

void init_shared_vars(int id) {
    for (int i = 0; i < NUM_SHARED_VARS; i++) {
        shared_vars[i] = id * i;
    }
}

void *thread_func(void *arg) {
    int id = *((int*)arg);
    int sum = 0;

    for (int i = 0; i < NUM_ITERATIONS; i++) {
        pthread_mutex_lock(&mutex);
        for (int j = 0; j < NUM_SHARED_VARS; j++) {
            shared_vars[j] += id;
        }
        pthread_mutex_unlock(&mutex);
    }

    return NULL;
}

int main() {
    pthread_t threads[NUM_THREADS];
    int ids[NUM_THREADS];

    for (int i = 0; i < NUM_THREADS; i++) {
        ids[i] = i;
        pthread_create(&threads[i], NULL, thread_func, &ids[i]);
    }

    for (int i = 0; i < NUM_THREADS; i++) {
        pthread_join(threads[i], NULL);
    }

    for (int i = 0; i < NUM_SHARED_VARS; i++) {
        printf("Shared Var %d: %d\n", i, shared_vars[i]);
    }

    return 0;
}