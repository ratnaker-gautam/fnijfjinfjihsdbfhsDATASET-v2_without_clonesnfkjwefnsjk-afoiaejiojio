//Falcon-180B DATASET v1.0 Category: Fitness Tracker ; Style: multi-threaded
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <pthread.h>

#define MAX_THREADS 10

// Struct to hold thread data
typedef struct {
    int id;
    char name[20];
} thread_data_t;

// Function to be executed by each thread
void *thread_function(void *arg) {
    thread_data_t *data = (thread_data_t *) arg;
    int count = 0;

    while (1) {
        printf("Thread %d (%s) is running...\n", data->id, data->name);
        count++;

        if (count == 10) {
            break;
        }
    }

    pthread_exit(0);
}

int main() {
    pthread_t threads[MAX_THREADS];
    thread_data_t data[MAX_THREADS];
    int i, rc;

    // Initialize thread data
    for (i = 0; i < MAX_THREADS; i++) {
        sprintf(data[i].name, "Thread %d", i + 1);
        data[i].id = i + 1;
    }

    // Create threads
    for (i = 0; i < MAX_THREADS; i++) {
        rc = pthread_create(&threads[i], NULL, thread_function, (void *) &data[i]);

        if (rc) {
            printf("Error: Unable to create thread, %d\n", rc);
            exit(-1);
        }
    }

    // Join threads
    for (i = 0; i < MAX_THREADS; i++) {
        pthread_join(threads[i], NULL);
    }

    return 0;
}