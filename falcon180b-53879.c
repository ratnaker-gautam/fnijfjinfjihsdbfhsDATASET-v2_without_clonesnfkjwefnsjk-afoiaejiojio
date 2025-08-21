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

// Define the thread function
void *thread_func(void *arg) {
    thread_data_t *data = (thread_data_t *) arg;
    printf("Thread %d started\n", data->id);
    data->func(data->arg);
    printf("Thread %d ended\n", data->id);
    return NULL;
}

// Create a new thread
void create_thread(thread_data_t *data) {
    pthread_t thread;
    int ret;

    ret = pthread_create(&thread, NULL, thread_func, data);
    if (ret!= 0) {
        printf("Error creating thread: %s\n", strerror(ret));
        exit(1);
    }
}

// Join a thread
void join_thread(pthread_t thread) {
    int ret;

    ret = pthread_join(thread, NULL);
    if (ret!= 0) {
        printf("Error joining thread: %s\n", strerror(ret));
        exit(1);
    }
}

// Main function
int main() {
    int i;
    pthread_t threads[MAX_THREADS];
    thread_data_t data[MAX_THREADS];

    // Initialize the thread data
    for (i = 0; i < MAX_THREADS; i++) {
        data[i].id = i + 1;
        data[i].func = &thread_func;
        data[i].arg = (void *) i;
    }

    // Create the threads
    for (i = 0; i < MAX_THREADS; i++) {
        create_thread(&data[i]);
    }

    // Join the threads
    for (i = 0; i < MAX_THREADS; i++) {
        join_thread(threads[i]);
    }

    return 0;
}