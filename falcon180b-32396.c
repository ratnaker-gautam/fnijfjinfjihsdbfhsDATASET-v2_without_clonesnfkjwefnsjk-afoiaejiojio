//Falcon-180B DATASET v1.0 Category: Threading Library Implementation ; Style: unmistakable
#include <stdio.h>
#include <stdlib.h>
#include <pthread.h>

// define the maximum number of threads
#define MAX_THREADS 10

// define the global shared variable
int shared_var = 0;

// define the mutex lock for the shared variable
pthread_mutex_t shared_var_mutex = PTHREAD_MUTEX_INITIALIZER;

// define the thread data structure
typedef struct {
    int id;
    void *(*func)(void *);
} thread_data_t;

// define the function that each thread will execute
void *thread_func(void *arg) {
    thread_data_t *data = arg;

    // lock the mutex for the shared variable
    pthread_mutex_lock(&shared_var_mutex);

    // increment the shared variable
    shared_var++;

    // print the thread ID and the current value of the shared variable
    printf("Thread %d: shared_var = %d\n", data->id, shared_var);

    // unlock the mutex for the shared variable
    pthread_mutex_unlock(&shared_var_mutex);

    // exit the thread
    return NULL;
}

// define the main function
int main() {
    // create an array of thread data structures
    thread_data_t threads[MAX_THREADS];

    // initialize the thread data structures
    for (int i = 0; i < MAX_THREADS; i++) {
        threads[i].id = i;
        threads[i].func = thread_func;
    }

    // create and start each thread
    for (int i = 0; i < MAX_THREADS; i++) {
        pthread_t thread_id;
        pthread_create(&thread_id, NULL, threads[i].func, &threads[i]);
    }

    // wait for all threads to finish
    for (int i = 0; i < MAX_THREADS; i++) {
        pthread_join(threads[i].id, NULL);
    }

    // print the final value of the shared variable
    printf("Final value of shared_var: %d\n", shared_var);

    return 0;
}