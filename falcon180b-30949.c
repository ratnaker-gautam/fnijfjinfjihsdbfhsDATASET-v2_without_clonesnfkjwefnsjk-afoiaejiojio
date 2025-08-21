//Falcon-180B DATASET v1.0 Category: Threading Library Implementation ; Style: ultraprecise
#include <stdio.h>
#include <stdlib.h>
#include <pthread.h>

// Define the number of threads
#define NUM_THREADS 5

// Define the stack size for each thread
#define STACK_SIZE (1024 * 1024) // 1MB

// Define the data structure for each thread
typedef struct {
    int id;
    char *name;
} thread_data_t;

// Define the function for each thread
void *thread_func(void *arg) {
    thread_data_t *data = (thread_data_t *) arg;
    printf("Thread %d (%s) is running...\n", data->id, data->name);
    return NULL;
}

// Define the main function
int main(int argc, char *argv[]) {
    pthread_t threads[NUM_THREADS];
    thread_data_t data[NUM_THREADS];

    // Initialize the data for each thread
    for (int i = 0; i < NUM_THREADS; i++) {
        data[i].id = i + 1;
        data[i].name = (char *) malloc(16);
        sprintf(data[i].name, "Thread %d", i + 1);
    }

    // Create the threads
    for (int i = 0; i < NUM_THREADS; i++) {
        pthread_create(&threads[i], NULL, thread_func, &data[i]);
    }

    // Join the threads
    for (int i = 0; i < NUM_THREADS; i++) {
        pthread_join(threads[i], NULL);
    }

    // Free the memory
    for (int i = 0; i < NUM_THREADS; i++) {
        free(data[i].name);
    }

    return 0;
}