//Falcon-180B DATASET v1.0 Category: Threading Library Implementation ; Style: minimalist
#include <stdio.h>
#include <stdlib.h>
#include <pthread.h>

// Struct for thread data
typedef struct thread_data {
    int id;
    void *(*func)(void *);
    void *arg;
} thread_data_t;

// Function prototypes
void *thread_func(void *data);
void create_threads(thread_data_t *threads, int num_threads);

// Main function
int main() {
    int num_threads = 5;
    thread_data_t threads[num_threads];

    // Initialize thread data
    for (int i = 0; i < num_threads; i++) {
        threads[i].id = i + 1;
        threads[i].func = &thread_func;
        threads[i].arg = (void *)i;
    }

    // Create threads
    create_threads(threads, num_threads);

    // Join threads
    for (int i = 0; i < num_threads; i++) {
        pthread_join(threads[i].id, NULL);
    }

    return 0;
}

// Thread function
void *thread_func(void *data) {
    int id = *(int *)data;
    printf("Thread %d started.\n", id);
    sleep(1);
    printf("Thread %d finished.\n", id);
    return NULL;
}

// Create threads
void create_threads(thread_data_t *threads, int num_threads) {
    for (int i = 0; i < num_threads; i++) {
        pthread_create(&threads[i].id, NULL, threads[i].func, threads[i].arg);
    }
}