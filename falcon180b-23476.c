//Falcon-180B DATASET v1.0 Category: Performance-Critical Component ; Style: scalable
#include <stdio.h>
#include <stdlib.h>
#include <pthread.h>
#include <semaphore.h>

#define MAX_THREADS 10
#define MAX_VALUE 1000000

int value = 0;
int count = 0;

sem_t mutex;
sem_t done;

void increment(void* arg) {
    int i = *(int*) arg;
    int iterations = MAX_VALUE / MAX_THREADS;

    for (int j = 0; j < iterations; j++) {
        sem_wait(&mutex);
        value++;
        count++;
        sem_post(&mutex);
    }

    if (i == MAX_THREADS - 1) {
        sem_wait(&done);
    }
}

int main(int argc, char* argv[]) {
    pthread_t threads[MAX_THREADS];
    int ids[MAX_THREADS];
    int i;

    sem_init(&mutex, 0, 1);
    sem_init(&done, 0, 0);

    for (i = 0; i < MAX_THREADS; i++) {
        ids[i] = i;
        pthread_create(&threads[i], NULL, increment, &ids[i]);
    }

    for (i = 0; i < MAX_THREADS; i++) {
        pthread_join(threads[i], NULL);
    }

    printf("Final value: %d\n", value);
    printf("Number of increments: %d\n", count);

    return 0;
}