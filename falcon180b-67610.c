//Falcon-180B DATASET v1.0 Category: Performance-Critical Component ; Style: distributed
#include <pthread.h>
#include <stdlib.h>
#include <stdio.h>

#define NUM_THREADS 4

// shared data
int shared_data = 0;

// mutex for shared data
pthread_mutex_t mutex = PTHREAD_MUTEX_INITIALIZER;

// thread function
void *thread_func(void *arg) {
    int thread_id = (int) arg;
    int local_data = 0;

    // lock mutex
    pthread_mutex_lock(&mutex);

    // update shared data
    shared_data += thread_id;

    // unlock mutex
    pthread_mutex_unlock(&mutex);

    // do some work
    for (int i = 0; i < 1000000; i++) {
        local_data += i;
    }

    // print results
    printf("Thread %d finished. Shared data: %d, local data: %d\n", thread_id, shared_data, local_data);

    return NULL;
}

int main() {
    pthread_t threads[NUM_THREADS];

    // create threads
    for (int i = 0; i < NUM_THREADS; i++) {
        pthread_create(&threads[i], NULL, thread_func, (void *)i);
    }

    // join threads
    for (int i = 0; i < NUM_THREADS; i++) {
        pthread_join(threads[i], NULL);
    }

    return 0;
}