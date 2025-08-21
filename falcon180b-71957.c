//Falcon-180B DATASET v1.0 Category: Performance-Critical Component ; Style: multi-threaded
#include <stdio.h>
#include <stdlib.h>
#include <pthread.h>

#define MAX_THREADS 10
#define MAX_ELEMENTS 1000000

// shared data structure
typedef struct {
    int data[MAX_ELEMENTS];
    int size;
} SharedData;

// shared data
SharedData shared_data;

// mutex for critical section
pthread_mutex_t mutex;

// thread function
void *thread_func(void *arg) {
    int thread_id = *((int *) arg);
    int i;

    // initialize data
    for (i = 0; i < shared_data.size; i++) {
        shared_data.data[i] = i * thread_id;
    }

    // print data
    for (i = 0; i < shared_data.size; i++) {
        printf("Thread %d: data[%d] = %d\n", thread_id, i, shared_data.data[i]);
    }

    return NULL;
}

int main() {
    int i;
    pthread_t threads[MAX_THREADS];

    // initialize shared data
    shared_data.size = MAX_ELEMENTS;

    // initialize mutex
    pthread_mutex_init(&mutex, NULL);

    // create threads
    for (i = 0; i < MAX_THREADS; i++) {
        pthread_create(&threads[i], NULL, thread_func, &i);
    }

    // join threads
    for (i = 0; i < MAX_THREADS; i++) {
        pthread_join(threads[i], NULL);
    }

    // destroy mutex
    pthread_mutex_destroy(&mutex);

    return 0;
}