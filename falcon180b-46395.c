//Falcon-180B DATASET v1.0 Category: System administration ; Style: multi-threaded
#include <stdio.h>
#include <stdlib.h>
#include <pthread.h>

#define NUM_THREADS 5
#define STACK_SIZE 4096

pthread_t threads[NUM_THREADS];
int thread_id[NUM_THREADS];

void *thread_func(void *arg) {
    int id = *(int *) arg;
    printf("Thread %d started\n", id);
    for (int i = 0; i < 10; i++) {
        printf("Thread %d is running\n", id);
        sleep(1);
    }
    printf("Thread %d finished\n", id);
    return NULL;
}

int main() {
    int rc;
    pthread_attr_t attr;

    rc = pthread_attr_init(&attr);
    if (rc) {
        fprintf(stderr, "Error initializing thread attributes\n");
        exit(1);
    }

    for (int i = 0; i < NUM_THREADS; i++) {
        thread_id[i] = i;
        rc = pthread_create(&threads[i], &attr, thread_func, (void *) &thread_id[i]);
        if (rc) {
            fprintf(stderr, "Error creating thread %d\n", i);
            exit(1);
        }
    }

    for (int i = 0; i < NUM_THREADS; i++) {
        rc = pthread_join(threads[i], NULL);
        if (rc) {
            fprintf(stderr, "Error joining thread %d\n", i);
            exit(1);
        }
    }

    printf("All threads have finished\n");

    return 0;
}