//Falcon-180B DATASET v1.0 Category: Threading Library Implementation ; Style: immersive
#include <stdio.h>
#include <stdlib.h>
#include <pthread.h>

// Define the number of threads
#define NUM_THREADS 5

// Define the stack size for each thread
#define STACK_SIZE 1024 * 1024

// Define the thread function prototype
void *thread_function(void *arg);

// Define the thread data structure
struct thread_data {
    int id;
    pthread_t thread_id;
};

// Define the main function
int main(int argc, char *argv[]) {
    int i;
    struct thread_data threads[NUM_THREADS];

    // Initialize all thread data structures
    for (i = 0; i < NUM_THREADS; i++) {
        threads[i].id = i + 1;
        pthread_create(&threads[i].thread_id, NULL, thread_function, &threads[i]);
    }

    // Join all threads
    for (i = 0; i < NUM_THREADS; i++) {
        pthread_join(threads[i].thread_id, NULL);
    }

    return 0;
}

// Define the thread function
void *thread_function(void *arg) {
    int id = *((int *) arg);
    char buffer[100];

    // Print the thread ID
    sprintf(buffer, "Thread %d is running...\n", id);
    printf(buffer);

    // Sleep for a random amount of time
    usleep(rand() % 1000000);

    // Print the thread ID again
    sprintf(buffer, "Thread %d is done.\n", id);
    printf(buffer);

    return NULL;
}