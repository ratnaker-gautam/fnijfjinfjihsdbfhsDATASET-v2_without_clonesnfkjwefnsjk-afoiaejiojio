//Falcon-180B DATASET v1.0 Category: Threading Library Implementation ; Style: introspective
#include <stdio.h>
#include <stdlib.h>
#include <pthread.h>

// Define the maximum number of threads
#define MAX_THREADS 10

// Define the thread data structure
typedef struct {
    int id;
    void *(*func)(void *);
    void *arg;
} thread_data_t;

// Define the thread function prototype
void *thread_func(void *arg);

// Define the main function
int main() {
    int i;
    pthread_t threads[MAX_THREADS];
    thread_data_t data[MAX_THREADS];

    // Initialize the thread data
    for (i = 0; i < MAX_THREADS; i++) {
        data[i].id = i;
        data[i].func = &thread_func;
        data[i].arg = (void *) i;
    }

    // Create the threads
    for (i = 0; i < MAX_THREADS; i++) {
        pthread_create(&threads[i], NULL, &thread_func, (void *) &data[i]);
    }

    // Join the threads
    for (i = 0; i < MAX_THREADS; i++) {
        pthread_join(threads[i], NULL);
    }

    return 0;
}

// Define the thread function
void *thread_func(void *arg) {
    int id = *(int *) arg;
    printf("Thread %d started.\n", id);

    // Simulate some work
    sleep(1);

    printf("Thread %d finished.\n", id);
    return NULL;
}