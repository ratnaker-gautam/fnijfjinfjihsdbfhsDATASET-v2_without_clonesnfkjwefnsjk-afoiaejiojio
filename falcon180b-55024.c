//Falcon-180B DATASET v1.0 Category: Threading Library Implementation ; Style: paranoid
#include <stdio.h>
#include <stdlib.h>
#include <pthread.h>

#define NUM_THREADS 10

int shared_data = 0;

void *thread_func(void *arg) {
    int thread_id = *(int *) arg;

    printf("Thread %d starting...\n", thread_id);
    fflush(stdout);

    for (int i = 0; i < 10; i++) {
        printf("Thread %d is working...\n", thread_id);
        fflush(stdout);
        usleep(100000); // Sleep for 100ms
    }

    printf("Thread %d finished.\n", thread_id);
    fflush(stdout);

    return NULL;
}

int main() {
    pthread_t threads[NUM_THREADS];
    int thread_ids[NUM_THREADS] = {0};

    printf("Creating %d threads...\n", NUM_THREADS);
    fflush(stdout);

    for (int i = 0; i < NUM_THREADS; i++) {
        int rc = pthread_create(&threads[i], NULL, thread_func, &thread_ids[i]);
        if (rc) {
            printf("Error creating thread %d: %d\n", i, rc);
            fflush(stdout);
            exit(1);
        }
    }

    printf("Waiting for threads to finish...\n");
    fflush(stdout);

    for (int i = 0; i < NUM_THREADS; i++) {
        void *retval;
        int rc = pthread_join(threads[i], &retval);
        if (rc) {
            printf("Error joining thread %d: %d\n", i, rc);
            fflush(stdout);
            exit(1);
        }
    }

    printf("All threads finished.\n");
    fflush(stdout);

    return 0;
}