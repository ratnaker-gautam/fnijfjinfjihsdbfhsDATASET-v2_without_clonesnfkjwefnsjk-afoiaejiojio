//Falcon-180B DATASET v1.0 Category: Data mining ; Style: multi-threaded
#include <stdio.h>
#include <stdlib.h>
#include <pthread.h>

#define MAX_THREADS 10
#define MAX_DATA_SIZE 1000

// Structure to hold thread data
typedef struct {
    int id;
    int start;
    int end;
} thread_data_t;

// Function to be executed by each thread
void *mine_data(void *arg) {
    int id = *(int *) arg;
    int start = (id * (MAX_DATA_SIZE / MAX_THREADS)) + 1;
    int end = ((id + 1) * (MAX_DATA_SIZE / MAX_THREADS)) - 1;

    // Simulate data mining
    for (int i = start; i <= end; i++) {
        printf("Thread %d is mining data from index %d to %d\n", id, start, end);
        fflush(stdout);
    }

    return NULL;
}

int main() {
    pthread_t threads[MAX_THREADS];
    int rc;
    int i;

    // Create threads
    for (i = 0; i < MAX_THREADS; i++) {
        rc = pthread_create(&threads[i], NULL, mine_data, (void *) &i);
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

    printf("Data mining completed successfully!\n");

    return 0;
}