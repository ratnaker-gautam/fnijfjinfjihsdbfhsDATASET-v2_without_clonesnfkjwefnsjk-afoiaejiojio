//Falcon-180B DATASET v1.0 Category: Task Scheduler ; Style: authentic
#include <stdio.h>
#include <stdlib.h>
#include <pthread.h>
#include <semaphore.h>
#include <time.h>

#define NUM_THREADS 5
#define STACK_SIZE 1024

sem_t mutex;
sem_t full;
sem_t empty;

int buffer[10];
int in = 0;
int out = 0;

void task(int id) {
    int count = 0;
    int value;

    while (count < 5) {
        sem_wait(&empty);
        sem_wait(&mutex);

        if ((out - in) % 10 == 0) {
            printf("Buffer is full. Task %d is waiting.\n", id);
            sem_post(&mutex);
            sem_post(&full);

            sleep(1);

            sem_wait(&empty);
            sem_wait(&mutex);
        }

        value = in % 100;
        in++;

        printf("Task %d added value %d to the buffer.\n", id, value);
        buffer[in % 10] = value;

        out++;
        sem_post(&mutex);
        sem_post(&full);

        count++;
        sleep(1);
    }

    pthread_exit(0);
}

int main() {
    pthread_t threads[NUM_THREADS];
    int ids[NUM_THREADS];

    sem_init(&mutex, 0, 1);
    sem_init(&full, 0, 0);
    sem_init(&empty, 0, 10);

    srand(time(NULL));

    for (int i = 0; i < NUM_THREADS; i++) {
        ids[i] = i;
        pthread_create(&threads[i], NULL, task, (void *)&ids[i]);
    }

    for (int i = 0; i < NUM_THREADS; i++) {
        pthread_join(threads[i], NULL);
    }

    sem_destroy(&mutex);
    sem_destroy(&full);
    sem_destroy(&empty);

    return 0;
}