//Falcon-180B DATASET v1.0 Category: Unit converter ; Style: multi-threaded
#include <stdio.h>
#include <stdlib.h>
#include <pthread.h>
#include <semaphore.h>

#define NUM_THREADS 4
#define NUM_CONVERSIONS 10

sem_t mutex;
sem_t empty;
sem_t full;

void *producer(void *arg) {
    int id = *(int *) arg;
    char *buffer[NUM_CONVERSIONS];
    int in = 0, out = 0;

    while (1) {
        sem_wait(&empty);
        sem_wait(&mutex);

        if (in == out) {
            printf("Producer %d is starved\n", id);
            sem_post(&mutex);
            continue;
        }

        sprintf(buffer[out], "%.2f", ((float) rand() / RAND_MAX) * 100);
        printf("Producer %d produced: %s\n", id, buffer[out]);

        out = (out + 1) % NUM_CONVERSIONS;
        in = (in + 1) % NUM_CONVERSIONS;

        sem_post(&mutex);
        sem_post(&full);
    }

    return NULL;
}

void *consumer(void *arg) {
    int id = *(int *) arg;
    char *buffer[NUM_CONVERSIONS];
    int in = 0, out = 0;

    while (1) {
        sem_wait(&full);
        sem_wait(&mutex);

        if (out == in) {
            printf("Consumer %d is starved\n", id);
            sem_post(&mutex);
            continue;
        }

        printf("Consumer %d consumed: %s\n", id, buffer[in]);

        in = (in + 1) % NUM_CONVERSIONS;
        out = (out + 1) % NUM_CONVERSIONS;

        sem_post(&mutex);
        sem_post(&empty);
    }

    return NULL;
}

int main() {
    int i;
    pthread_t threads[NUM_THREADS];
    void *status;

    sem_init(&mutex, 0, 1);
    sem_init(&empty, 0, NUM_CONVERSIONS);
    sem_init(&full, 0, 0);

    for (i = 0; i < NUM_THREADS; i++) {
        pthread_create(&threads[i], NULL, (i % 2 == 0)? producer : consumer, (void *) &i);
    }

    for (i = 0; i < NUM_THREADS; i++) {
        pthread_join(threads[i], &status);
    }

    sem_destroy(&mutex);
    sem_destroy(&empty);
    sem_destroy(&full);

    return 0;
}