//Falcon-180B DATASET v1.0 Category: Threading Library Implementation ; Style: minimalist
#include <stdio.h>
#include <stdlib.h>
#include <pthread.h>
#include <semaphore.h>
#include <unistd.h>

#define NUM_THREADS 10
#define MAX_NUM 100

sem_t mutex;
sem_t full;
sem_t empty;

int buffer[MAX_NUM];
int in = 0;
int out = 0;

void init_buffer() {
    for (int i = 0; i < MAX_NUM; i++) {
        buffer[i] = 0;
    }
}

void producer(void *param) {
    int id = *(int *) param;

    while (1) {
        sem_wait(&empty);
        sem_wait(&mutex);

        if ((out + 1) % MAX_NUM == in) {
            printf("Producer %d is waiting...\n", id);
            sem_post(&mutex);
            sem_post(&empty);
            sleep(1);
            continue;
        }

        buffer[out] = id;
        out = (out + 1) % MAX_NUM;

        printf("Producer %d produced %d\n", id, buffer[out]);
        sem_post(&mutex);
        sem_post(&full);

        sleep(1);
    }
}

void consumer(void *param) {
    int id = *(int *) param;

    while (1) {
        sem_wait(&full);
        sem_wait(&mutex);

        if (in == out) {
            printf("Consumer %d is waiting...\n", id);
            sem_post(&mutex);
            sem_post(&full);
            sleep(1);
            continue;
        }

        int num = buffer[in];
        in = (in + 1) % MAX_NUM;

        printf("Consumer %d consumed %d\n", id, num);
        sem_post(&mutex);
        sem_post(&empty);

        sleep(1);
    }
}

int main() {
    pthread_t threads[NUM_THREADS];
    int ids[NUM_THREADS];

    init_buffer();

    sem_init(&mutex, 0, 1);
    sem_init(&full, 0, 0);
    sem_init(&empty, 0, MAX_NUM);

    for (int i = 0; i < NUM_THREADS; i++) {
        ids[i] = i;
        pthread_create(&threads[i], NULL, (void *)producer, &ids[i]);
        pthread_create(&threads[i], NULL, (void *)consumer, &ids[i]);
    }

    for (int i = 0; i < NUM_THREADS; i++) {
        pthread_join(threads[i], NULL);
    }

    return 0;
}