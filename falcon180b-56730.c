//Falcon-180B DATASET v1.0 Category: Error handling ; Style: multi-threaded
#include <stdio.h>
#include <stdlib.h>
#include <pthread.h>

#define NUM_THREADS 5

void *thread_function(void *param);
void handle_error(char *message);

int main() {
    pthread_t threads[NUM_THREADS];
    int rc;
    int i;

    for (i = 0; i < NUM_THREADS; i++) {
        rc = pthread_create(&threads[i], NULL, thread_function, (void *)i);
        if (rc) {
            handle_error("Error creating thread");
        }
    }

    for (i = 0; i < NUM_THREADS; i++) {
        rc = pthread_join(threads[i], NULL);
        if (rc) {
            handle_error("Error joining thread");
        }
    }

    return 0;
}

void *thread_function(void *param) {
    int thread_id = (int)param;

    printf("Thread %d started\n", thread_id);

    // Simulate some work
    int i;
    for (i = 0; i < 1000000; i++) {
        int a = i * 2;
    }

    printf("Thread %d finished\n", thread_id);

    return NULL;
}

void handle_error(char *message) {
    fprintf(stderr, "Error: %s\n", message);
    exit(1);
}