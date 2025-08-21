//Falcon-180B DATASET v1.0 Category: Threading Library Implementation ; Style: complete
#include <stdio.h>
#include <stdlib.h>
#include <pthread.h>
#include <semaphore.h>

#define NUM_THREADS 10
#define NUM_LOOPS 1000000

int shared_data = 0;

sem_t mutex;

void increment_shared_data() {
    sem_wait(&mutex);
    shared_data++;
    sem_post(&mutex);
}

void *thread_function(void *arg) {
    int i;
    for (i = 0; i < NUM_LOOPS; i++) {
        increment_shared_data();
    }
    return NULL;
}

int main() {
    pthread_t threads[NUM_THREADS];
    int rc;
    void *status;

    sem_init(&mutex, 0, 1);

    for (int i = 0; i < NUM_THREADS; i++) {
        rc = pthread_create(&threads[i], NULL, thread_function, NULL);
        if (rc) {
            printf("Error: unable to create thread, %d\n", rc);
            exit(-1);
        }
    }

    for (int i = 0; i < NUM_THREADS; i++) {
        rc = pthread_join(threads[i], &status);
        if (rc) {
            printf("Error: unable to join thread, %d\n", rc);
            exit(-1);
        }
    }

    printf("Shared data: %d\n", shared_data);

    return 0;
}