//Falcon-180B DATASET v1.0 Category: Performance-Critical Component ; Style: multi-threaded
#include <stdio.h>
#include <stdlib.h>
#include <pthread.h>
#include <semaphore.h>
#include <time.h>

#define NUM_THREADS 10
#define NUM_OPERATIONS 1000000

int shared_data = 0;

sem_t mutex;

void *thread_function(void *arg) {
    int id = *(int *) arg;
    int local_data = 0;

    for (int i = 0; i < NUM_OPERATIONS; i++) {
        sem_wait(&mutex);
        shared_data++;
        local_data++;
        sem_post(&mutex);
    }

    printf("Thread %d finished with local data %d\n", id, local_data);
    return NULL;
}

int main() {
    pthread_t threads[NUM_THREADS];
    int ids[NUM_THREADS];

    sem_init(&mutex, 0, 1);

    srand(time(NULL));

    for (int i = 0; i < NUM_THREADS; i++) {
        ids[i] = i;
        pthread_create(&threads[i], NULL, thread_function, &ids[i]);
    }

    for (int i = 0; i < NUM_THREADS; i++) {
        pthread_join(threads[i], NULL);
    }

    sem_destroy(&mutex);

    printf("Shared data: %d\n", shared_data);

    return 0;
}