//Falcon-180B DATASET v1.0 Category: Threading Library Implementation ; Style: expert-level
#include <stdio.h>
#include <stdlib.h>
#include <pthread.h>
#include <semaphore.h>

#define NUM_THREADS 10
#define MAX_VALUE 100

int shared_data = 0;
sem_t mutex;
sem_t empty, full;

void init_semaphores() {
    sem_init(&mutex, 0, 1);
    sem_init(&empty, 0, NUM_THREADS);
    sem_init(&full, 0, 0);
}

void *producer(void *param) {
    int id = *(int *) param;
    int value = id * 10;

    printf("Producer %d started with value %d\n", id, value);

    for (int i = 0; i < 10; i++) {
        sem_wait(&empty);
        sem_wait(&mutex);

        shared_data += value;
        printf("Producer %d added %d to shared data (current value: %d)\n", id, value, shared_data);

        sem_post(&mutex);
        sem_post(&full);

        value += 10;
        usleep(100000); // Sleep for a short time to simulate work
    }

    printf("Producer %d finished\n", id);
    return NULL;
}

void *consumer(void *param) {
    int id = *(int *) param;

    printf("Consumer %d started\n", id);

    for (int i = 0; i < 10; i++) {
        sem_wait(&full);
        sem_wait(&mutex);

        int diff = shared_data - (id * 10);
        if (diff >= 0) {
            shared_data -= (id * 10);
            printf("Consumer %d subtracted %d from shared data (current value: %d)\n", id, id * 10, shared_data);
        } else {
            printf("Consumer %d could not subtract value (current value: %d)\n", id, shared_data);
        }

        sem_post(&mutex);
        sem_post(&empty);

        usleep(100000); // Sleep for a short time to simulate work
    }

    printf("Consumer %d finished\n", id);
    return NULL;
}

int main() {
    pthread_t threads[NUM_THREADS * 2];
    int ids[NUM_THREADS];

    srand(time(NULL));
    for (int i = 0; i < NUM_THREADS; i++) {
        ids[i] = rand() % MAX_VALUE;
        printf("Thread %d has ID %d\n", i, ids[i]);
    }

    init_semaphores();

    for (int i = 0; i < NUM_THREADS; i++) {
        pthread_create(&threads[i], NULL, producer, &ids[i]);
        pthread_create(&threads[NUM_THREADS + i], NULL, consumer, &ids[i]);
    }

    for (int i = 0; i < NUM_THREADS * 2; i++) {
        pthread_join(threads[i], NULL);
    }

    return 0;
}