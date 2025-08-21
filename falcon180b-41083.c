//Falcon-180B DATASET v1.0 Category: Threading Library Implementation ; Style: decentralized
#include <stdio.h>
#include <stdlib.h>
#include <pthread.h>
#include <semaphore.h>
#include <time.h>

#define NUM_THREADS 5
#define MAX_COUNT 100

int count = 0;
sem_t mutex;
sem_t full;
sem_t empty;

void *producer(void *arg) {
    int id = *(int *) arg;
    char name[20];
    snprintf(name, sizeof(name), "Producer %d", id);
    printf("Starting %s\n", name);
    fflush(stdout);

    for (int i = 0; i < 10; i++) {
        sem_wait(&empty);
        sem_post(&full);
        count++;
        printf("%s produced %d\n", name, count);
        fflush(stdout);
        sleep(1);
    }

    pthread_exit(NULL);
}

void *consumer(void *arg) {
    int id = *(int *) arg;
    char name[20];
    snprintf(name, sizeof(name), "Consumer %d", id);
    printf("Starting %s\n", name);
    fflush(stdout);

    for (int i = 0; i < 10; i++) {
        sem_wait(&full);
        sem_post(&empty);
        count--;
        printf("%s consumed %d\n", name, count);
        fflush(stdout);
        sleep(2);
    }

    pthread_exit(NULL);
}

int main() {
    pthread_t threads[NUM_THREADS];
    int ids[NUM_THREADS];

    sem_init(&mutex, 0, 1);
    sem_init(&full, 0, 0);
    sem_init(&empty, 0, MAX_COUNT);

    srand(time(NULL));

    for (int i = 0; i < NUM_THREADS; i++) {
        ids[i] = i;
        pthread_create(&threads[i], NULL, (i % 2 == 0)? producer : consumer, &ids[i]);
    }

    for (int i = 0; i < NUM_THREADS; i++) {
        pthread_join(threads[i], NULL);
    }

    sem_destroy(&mutex);
    sem_destroy(&full);
    sem_destroy(&empty);

    return 0;
}