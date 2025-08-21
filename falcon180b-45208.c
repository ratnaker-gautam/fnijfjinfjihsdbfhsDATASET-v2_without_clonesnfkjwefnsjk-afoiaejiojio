//Falcon-180B DATASET v1.0 Category: Threading Library Implementation ; Style: active
#include <stdio.h>
#include <stdlib.h>
#include <pthread.h>
#include <semaphore.h>
#include <time.h>

#define NUM_THREADS 5
#define NUM_LOOPS 10

sem_t mutex;
sem_t thread_sem[NUM_THREADS];

void *thread_func(void *arg) {
    int id = *(int *) arg;
    int loops = NUM_LOOPS / NUM_THREADS;
    int i;

    for (i = 0; i < loops; i++) {
        sem_wait(&thread_sem[id]);
        sem_wait(&mutex);
        printf("Thread %d is printing %d\n", id, i);
        sem_post(&mutex);
        sem_post(&thread_sem[id+1]);
    }

    return NULL;
}

int main() {
    int i;
    pthread_t threads[NUM_THREADS];
    int ids[NUM_THREADS];

    sem_init(&mutex, 0, 1);
    for (i = 0; i < NUM_THREADS; i++) {
        sem_init(&thread_sem[i], 0, 0);
    }

    srand(time(NULL));
    for (i = 0; i < NUM_THREADS; i++) {
        ids[i] = i;
        pthread_create(&threads[i], NULL, thread_func, &ids[i]);
    }

    for (i = 0; i < NUM_THREADS; i++) {
        pthread_join(threads[i], NULL);
    }

    return 0;
}