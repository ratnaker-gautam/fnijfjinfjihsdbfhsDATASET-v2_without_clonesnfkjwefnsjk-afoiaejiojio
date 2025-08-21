//Falcon-180B DATASET v1.0 Category: Threading Library Implementation ; Style: minimalist
#include <stdio.h>
#include <stdlib.h>
#include <pthread.h>
#include <semaphore.h>
#include <time.h>

#define NUM_THREADS 5
#define MAX_VALUE 100

sem_t lock;
int shared_value = 0;

void *increment_value(void *arg) {
    int thread_num = *(int *) arg;
    int i;

    for (i = 0; i < 10; i++) {
        sem_wait(&lock);
        shared_value++;
        printf("Thread %d incremented value to %d\n", thread_num, shared_value);
        sem_post(&lock);
        usleep(100000); // sleep for 100ms
    }

    return NULL;
}

int main() {
    pthread_t threads[NUM_THREADS];
    int i;
    int rc;
    void *status;

    sem_init(&lock, 0, 1);

    for (i = 0; i < NUM_THREADS; i++) {
        rc = pthread_create(&threads[i], NULL, increment_value, (void *) &i);
        if (rc) {
            printf("Error: Unable to create thread, %d\n", rc);
            exit(-1);
        }
    }

    for (i = 0; i < NUM_THREADS; i++) {
        rc = pthread_join(threads[i], &status);
        if (rc) {
            printf("Error: Unable to join with thread, %d\n", rc);
            exit(-1);
        }
    }

    sem_destroy(&lock);

    return 0;
}