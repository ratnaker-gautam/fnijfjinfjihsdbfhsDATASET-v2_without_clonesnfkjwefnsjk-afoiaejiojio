//Falcon-180B DATASET v1.0 Category: Threading Library Implementation ; Style: surprised
#include <stdio.h>
#include <stdlib.h>
#include <pthread.h>

// Define the maximum number of threads that can be created
#define MAX_THREADS 10

// Define the structure for thread data
typedef struct {
    int thread_id;
    char *message;
} ThreadData;

// Function to be executed by each thread
void *print_message(void *data) {
    ThreadData *tdata = (ThreadData *) data;
    printf("Thread %d says: %s\n", tdata->thread_id, tdata->message);
    return NULL;
}

int main() {
    pthread_t threads[MAX_THREADS];
    ThreadData data[MAX_THREADS];
    int i, rc;

    // Initialize random seed
    srand(time(NULL));

    // Create thread data
    for(i=0; i<MAX_THREADS; i++) {
        data[i].thread_id = i+1;
        data[i].message = (char *) malloc(20);
        sprintf(data[i].message, "Hello from thread %d!", i+1);
    }

    // Create threads
    for(i=0; i<MAX_THREADS; i++) {
        rc = pthread_create(&threads[i], NULL, print_message, (void *) &data[i]);
        if(rc) {
            printf("Error: Unable to create thread, %d\n", rc);
            exit(-1);
        }
    }

    // Join with all threads
    for(i=0; i<MAX_THREADS; i++) {
        pthread_join(threads[i], NULL);
    }

    return 0;
}