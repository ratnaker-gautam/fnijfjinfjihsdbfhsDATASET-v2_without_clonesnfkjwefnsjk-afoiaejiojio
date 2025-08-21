//Falcon-180B DATASET v1.0 Category: Threading Library Implementation ; Style: excited
#include <stdio.h>
#include <stdlib.h>
#include <pthread.h>

// Define the maximum number of threads that can be created
#define MAX_THREADS 10

// Define the structure for thread data
typedef struct {
    int thread_id;
    char *message;
} thread_data_t;

// Function to be executed by each thread
void *thread_function(void *arg) {
    thread_data_t *data = (thread_data_t *) arg;

    // Print the thread ID and message
    printf("Thread %d: %s\n", data->thread_id, data->message);

    return NULL;
}

int main() {
    pthread_t threads[MAX_THREADS];
    int rc, i;
    thread_data_t data[MAX_THREADS];

    // Initialize random seed
    srand(time(NULL));

    // Create thread data
    for (i = 0; i < MAX_THREADS; i++) {
        data[i].thread_id = i + 1;
        data[i].message = (char *) malloc(20 * sizeof(char));
        sprintf(data[i].message, "Thread %d message", i + 1);
    }

    // Create threads
    for (i = 0; i < MAX_THREADS; i++) {
        rc = pthread_create(&threads[i], NULL, thread_function, (void *) &data[i]);
        if (rc) {
            printf("Error: unable to create thread, %d\n", rc);
            exit(-1);
        }
    }

    // Join threads
    for (i = 0; i < MAX_THREADS; i++) {
        rc = pthread_join(threads[i], NULL);
        if (rc) {
            printf("Error: unable to join thread, %d\n", rc);
            exit(-1);
        }
    }

    return 0;
}