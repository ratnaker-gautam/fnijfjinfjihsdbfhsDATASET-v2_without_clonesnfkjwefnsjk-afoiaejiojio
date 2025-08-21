//GEMINI-pro DATASET v1.0 Category: Threading Library Implementation ; Style: scalable
#include <pthread.h>
#include <stdio.h>
#include <stdlib.h>

#define NUM_THREADS 4

// A thread argument structure
typedef struct {
    int tid;
    int num;
} thread_arg_t;

// A thread function
void *thread_func(void *arg) {
    thread_arg_t *args = (thread_arg_t *)arg;
    int i;

    // Do some work
    for (i = 0; i < args->num; i++) {
        printf("Thread %d: %d\n", args->tid, i);
    }

    // Return NULL to indicate success
    return NULL;
}

int main(void) {
    // Create a thread pool
    pthread_t threads[NUM_THREADS];

    // Create thread arguments
    thread_arg_t args[NUM_THREADS];

    // Create threads
    for (int i = 0; i < NUM_THREADS; i++) {
        args[i].tid = i;
        args[i].num = 10;
        pthread_create(&threads[i], NULL, thread_func, &args[i]);
    }

    // Join threads
    for (int i = 0; i < NUM_THREADS; i++) {
        pthread_join(threads[i], NULL);
    }

    // Destroy the thread pool
    for (int i = 0; i < NUM_THREADS; i++) {
        pthread_detach(threads[i]);
    }

    return 0;
}