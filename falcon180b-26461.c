//Falcon-180B DATASET v1.0 Category: Bitwise operations ; Style: multi-threaded
#include <stdio.h>
#include <stdlib.h>
#include <pthread.h>
#include <semaphore.h>

sem_t mutex;
sem_t empty, full;

int buffer[10];
int in = 0, out = 0;

void init() {
    sem_init(&mutex, 0, 1);
    sem_init(&empty, 0, 10);
    sem_init(&full, 0, 0);
}

void enqueue(int value) {
    sem_wait(&empty);
    sem_wait(&mutex);
    buffer[in] = value;
    in = (in + 1) % 10;
    sem_post(&mutex);
    sem_post(&full);
}

int dequeue() {
    int value;
    sem_wait(&full);
    sem_wait(&mutex);
    value = buffer[out];
    out = (out + 1) % 10;
    sem_post(&mutex);
    sem_post(&empty);
    return value;
}

void* producer(void* arg) {
    int i, value = 0;
    for (i = 0; i < 20; i++) {
        value++;
        enqueue(value);
        printf("Produced: %d\n", value);
        sleep(1);
    }
    return NULL;
}

void* consumer(void* arg) {
    int value;
    while (1) {
        value = dequeue();
        printf("Consumed: %d\n", value);
        sleep(2);
    }
    return NULL;
}

int main() {
    pthread_t thread_id[2];
    int i;

    init();

    for (i = 0; i < 2; i++) {
        if (i == 0)
            pthread_create(&thread_id[i], NULL, producer, NULL);
        else
            pthread_create(&thread_id[i], NULL, consumer, NULL);
    }

    for (i = 0; i < 2; i++) {
        pthread_join(thread_id[i], NULL);
    }

    return 0;
}