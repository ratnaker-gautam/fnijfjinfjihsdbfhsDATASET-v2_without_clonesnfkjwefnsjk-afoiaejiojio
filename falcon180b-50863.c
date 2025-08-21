//Falcon-180B DATASET v1.0 Category: Threading Library Implementation ; Style: paranoid
#include <stdio.h>
#include <stdlib.h>
#include <pthread.h>

// Define the maximum number of threads
#define MAX_THREADS 10

// Thread data structure
typedef struct thread_data {
    int id;
    char *name;
} thread_data_t;

// Function to be executed by each thread
void *thread_function(void *arg) {
    thread_data_t *data = (thread_data_t *) arg;
    printf("Thread %d (%s) is running...\n", data->id, data->name);
    return NULL;
}

// Main function
int main() {
    pthread_t threads[MAX_THREADS];
    thread_data_t data[MAX_THREADS];
    int rc, i;

    // Initialize thread data
    for (i = 0; i < MAX_THREADS; i++) {
        data[i].id = i + 1;
        data[i].name = (char *) malloc(20);
        sprintf(data[i].name, "Thread %d", i + 1);
    }

    // Create threads
    for (i = 0; i < MAX_THREADS; i++) {
        rc = pthread_create(&threads[i], NULL, thread_function, (void *) &data[i]);
        if (rc) {
            printf("ERROR: Unable to create thread, %d\n", rc);
            exit(-1);
        }
    }

    // Join threads
    for (i = 0; i < MAX_THREADS; i++) {
        rc = pthread_join(threads[i], NULL);
        if (rc) {
            printf("ERROR: Unable to join thread, %d\n", rc);
            exit(-1);
        }
    }

    printf("All threads have finished.\n");

    return 0;
}