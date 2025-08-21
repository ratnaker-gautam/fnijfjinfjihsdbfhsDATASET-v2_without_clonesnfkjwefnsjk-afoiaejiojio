//Falcon-180B DATASET v1.0 Category: Fitness Tracker ; Style: multi-threaded
#include <stdio.h>
#include <stdlib.h>
#include <pthread.h>

// Define the maximum number of threads
#define MAX_THREADS 5

// Define the number of steps per minute for a brisk walk
#define STEPS_PER_MINUTE 100

// Define the structure for the thread data
typedef struct {
    int id;
    int steps;
} thread_data_t;

// Define the function for the thread
void *thread_func(void *arg) {
    thread_data_t *data = (thread_data_t *) arg;
    int i;

    for (i = 0; i < 60; i++) {
        data->steps += STEPS_PER_MINUTE;
        printf("Thread %d took %d steps in minute %d\n", data->id, data->steps, i+1);
        sleep(1);
    }

    return NULL;
}

int main() {
    pthread_t threads[MAX_THREADS];
    thread_data_t data[MAX_THREADS];
    int i;

    // Initialize the thread data
    for (i = 0; i < MAX_THREADS; i++) {
        data[i].id = i;
        data[i].steps = 0;
    }

    // Create the threads
    for (i = 0; i < MAX_THREADS; i++) {
        pthread_create(&threads[i], NULL, thread_func, (void *) &data[i]);
    }

    // Join the threads
    for (i = 0; i < MAX_THREADS; i++) {
        pthread_join(threads[i], NULL);
    }

    return 0;
}