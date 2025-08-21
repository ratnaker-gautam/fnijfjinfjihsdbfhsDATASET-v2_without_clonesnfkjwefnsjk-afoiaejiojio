//Falcon-180B DATASET v1.0 Category: Threading Library Implementation ; Style: Linus Torvalds
#include <stdio.h>
#include <stdlib.h>
#include <pthread.h>

// Define the maximum number of threads that can be created
#define MAX_THREADS 10

// Define the structure for passing data to threads
typedef struct {
    int thread_id;
    char message[50];
} thread_data;

// Function to be executed by each thread
void *print_message(void *arg) {
    thread_data *data = (thread_data *) arg;
    printf("Thread %d: %s\n", data->thread_id, data->message);
    return NULL;
}

int main() {
    pthread_t threads[MAX_THREADS];
    int i, rc;
    thread_data data[MAX_THREADS];

    // Initialize random seed
    srand(time(NULL));

    // Create threads
    for (i = 0; i < MAX_THREADS; i++) {
        data[i].thread_id = i + 1;
        sprintf(data[i].message, "Hello from thread %d!", i + 1);
        rc = pthread_create(&threads[i], NULL, print_message, (void *) &data[i]);
        if (rc) {
            printf("Error: Unable to create thread %d, %s\n", i + 1, strerror(rc));
            exit(1);
        }
    }

    // Join threads
    for (i = 0; i < MAX_THREADS; i++) {
        rc = pthread_join(threads[i], NULL);
        if (rc) {
            printf("Error: Unable to join thread %d, %s\n", i + 1, strerror(rc));
            exit(1);
        }
    }

    printf("All threads have finished executing.\n");
    return 0;
}