//Falcon-180B DATASET v1.0 Category: Performance-Critical Component ; Style: multi-threaded
#include <stdio.h>
#include <stdlib.h>
#include <pthread.h>
#include <semaphore.h>

#define NUM_THREADS 10
#define NUM_OPERATIONS 1000000

int shared_data = 0;
sem_t mutex;

void* thread_func(void* arg) {
    int thread_id = (int) arg;
    int local_data = 0;

    for (int i = 0; i < NUM_OPERATIONS; i++) {
        sem_wait(&mutex);
        local_data += shared_data;
        shared_data++;
        sem_post(&mutex);
    }

    printf("Thread %d finished with local_data = %d\n", thread_id, local_data);
    return NULL;
}

int main() {
    pthread_t threads[NUM_THREADS];
    int rc;
    void* status;

    sem_init(&mutex, 0, 1);

    for (int i = 0; i < NUM_THREADS; i++) {
        rc = pthread_create(&threads[i], NULL, thread_func, (void*) i);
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

    sem_destroy(&mutex);

    return 0;
}