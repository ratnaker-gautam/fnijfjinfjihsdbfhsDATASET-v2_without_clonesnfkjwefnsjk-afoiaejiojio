//Falcon-180B DATASET v1.0 Category: Threading Library Implementation ; Style: sophisticated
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
} ThreadData;

// Define the thread function prototype
void *thread_func(void *arg);

// Create a new thread
void create_thread(ThreadData *data) {
    pthread_t thread_id;
    int ret;

    // Create a new thread
    ret = pthread_create(&thread_id, NULL, thread_func, data);

    // Check if the thread was created successfully
    if (ret!= 0) {
        printf("Error: Unable to create thread %d.\n", data->id);
        exit(1);
    }
}

// Join a thread
void join_thread(pthread_t thread_id) {
    int ret;

    // Join the thread
    ret = pthread_join(thread_id, NULL);

    // Check if the thread was joined successfully
    if (ret!= 0) {
        printf("Error: Unable to join thread.\n");
        exit(1);
    }
}

// Thread function
void *thread_func(void *arg) {
    ThreadData *data = arg;
    void *ret;

    // Call the thread function
    ret = data->func(data->arg);

    // Exit the thread
    return ret;
}

// Main function
int main() {
    int i;
    ThreadData threads[MAX_THREADS];
    pthread_t thread_ids[MAX_THREADS];

    // Initialize the threads
    for (i = 0; i < MAX_THREADS; i++) {
        threads[i].id = i;
        threads[i].func = NULL;
        threads[i].arg = NULL;
    }

    // Create the threads
    for (i = 0; i < MAX_THREADS; i++) {
        create_thread(&threads[i]);
    }

    // Join the threads
    for (i = 0; i < MAX_THREADS; i++) {
        join_thread(thread_ids[i]);
    }

    // Exit the program
    return 0;
}