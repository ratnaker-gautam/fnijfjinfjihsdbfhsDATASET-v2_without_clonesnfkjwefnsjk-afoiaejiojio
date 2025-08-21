//Falcon-180B DATASET v1.0 Category: Threading Library Implementation ; Style: inquisitive
#include <stdio.h>
#include <stdlib.h>
#include <pthread.h>
#include <semaphore.h>
#include <time.h>

#define NUM_THREADS 5
#define NUM_LOOPS 10

int shared_data = 0;
sem_t mutex;

void *thread_func(void *arg) {
    int id = *(int *) arg;
    int loops = NUM_LOOPS;

    while (loops-- > 0) {
        sem_wait(&mutex);
        shared_data++;
        printf("Thread %d incremented shared data to %d\n", id, shared_data);
        sem_post(&mutex);
        sleep(1);
    }

    return NULL;
}

int main() {
    pthread_t threads[NUM_THREADS];
    int ids[NUM_THREADS] = {1, 2, 3, 4, 5};
    int rc;

    sem_init(&mutex, 0, 1);

    for (int i = 0; i < NUM_THREADS; i++) {
        rc = pthread_create(&threads[i], NULL, thread_func, &ids[i]);
        if (rc) {
            printf("Error: unable to create thread, %d\n", rc);
            exit(-1);
        }
    }

    for (int i = 0; i < NUM_THREADS; i++) {
        pthread_join(threads[i], NULL);
    }

    sem_destroy(&mutex);

    return 0;
}