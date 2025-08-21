//Falcon-180B DATASET v1.0 Category: Threading Library Implementation ; Style: immersive
#include <stdio.h>
#include <stdlib.h>
#include <pthread.h>

// Define the number of threads
#define NUM_THREADS 4

// Define the stack size for each thread
#define STACK_SIZE 4096

// Define the structure for passing data to threads
struct v {
    int tid;
    int value;
};

// Function to be executed by each thread
void* thread_func(void* arg) {
    struct v* data = (struct v*) arg;
    int tid = data->tid;
    int value = data->value;

    // Do some work
    for (int i = 0; i < value; i++) {
        printf("Thread %d is working...\n", tid);
        sleep(1);
    }

    return NULL;
}

int main() {
    // Initialize variables
    pthread_t threads[NUM_THREADS];
    struct v data[NUM_THREADS];

    // Initialize random seed
    srand(time(NULL));

    // Create threads
    for (int i = 0; i < NUM_THREADS; i++) {
        data[i].tid = i;
        data[i].value = rand() % 10 + 1;

        int rc = pthread_create(&threads[i], NULL, thread_func, &data[i]);
        if (rc) {
            printf("Error: unable to create thread, %d\n", rc);
            exit(-1);
        }
    }

    // Join threads
    for (int i = 0; i < NUM_THREADS; i++) {
        pthread_join(threads[i], NULL);
    }

    return 0;
}