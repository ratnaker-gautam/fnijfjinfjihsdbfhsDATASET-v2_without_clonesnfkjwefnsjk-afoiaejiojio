//Falcon-180B DATASET v1.0 Category: Interprocess communication ; Style: multi-threaded
#include <stdio.h>
#include <stdlib.h>
#include <unistd.h>
#include <pthread.h>
#include <semaphore.h>

#define BUFFER_SIZE 10

int buffer[BUFFER_SIZE];
int in = 0, out = 0;

sem_t mutex;
sem_t full, empty;

void init_semaphores() {
    sem_init(&mutex, 0, 1);
    sem_init(&full, 0, 0);
    sem_init(&empty, 0, BUFFER_SIZE);
}

void push(int value) {
    sem_wait(&empty);
    sem_wait(&mutex);

    buffer[in] = value;
    in = (in + 1) % BUFFER_SIZE;

    sem_post(&mutex);
    sem_post(&full);
}

int pop() {
    int value;
    sem_wait(&full);
    sem_wait(&mutex);

    value = buffer[out];
    out = (out + 1) % BUFFER_SIZE;

    sem_post(&mutex);
    sem_post(&empty);

    return value;
}

void *producer(void *arg) {
    int i;

    for (i = 0; i < 10; i++) {
        push(i);
        sleep(1);
    }

    return NULL;
}

void *consumer(void *arg) {
    int i;

    for (i = 0; i < 10; i++) {
        pop();
        sleep(1);
    }

    return NULL;
}

int main() {
    pthread_t thread_id[2];

    init_semaphores();

    pthread_create(&thread_id[0], NULL, producer, NULL);
    pthread_create(&thread_id[1], NULL, consumer, NULL);

    pthread_join(thread_id[0], NULL);
    pthread_join(thread_id[1], NULL);

    return 0;
}