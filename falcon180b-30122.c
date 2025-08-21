//Falcon-180B DATASET v1.0 Category: Threading Library Implementation ; Style: detailed
#include <stdio.h>
#include <stdlib.h>
#include <pthread.h>

#define MAX_THREADS 10
#define STACK_SIZE 1024

typedef struct {
    pthread_t thread_id;
    int index;
} thread_data_t;

void *run_thread(void *data) {
    thread_data_t *thread_data = (thread_data_t*) data;
    printf("Thread %d started.\n", thread_data->index);
    sleep(1);
    printf("Thread %d finished.\n", thread_data->index);
    return NULL;
}

int main() {
    pthread_t threads[MAX_THREADS];
    thread_data_t thread_data[MAX_THREADS];
    int i;

    // Initialize thread data
    for (i = 0; i < MAX_THREADS; i++) {
        thread_data[i].index = i;
    }

    // Create threads
    for (i = 0; i < MAX_THREADS; i++) {
        int rc = pthread_create(&threads[i], NULL, run_thread, &thread_data[i]);
        if (rc) {
            printf("Error: Unable to create thread, %d\n", rc);
            exit(-1);
        }
    }

    // Join threads
    for (i = 0; i < MAX_THREADS; i++) {
        int rc = pthread_join(threads[i], NULL);
        if (rc) {
            printf("Error: Unable to join thread, %d\n", rc);
            exit(-1);
        }
    }

    printf("All threads have finished.\n");
    return 0;
}