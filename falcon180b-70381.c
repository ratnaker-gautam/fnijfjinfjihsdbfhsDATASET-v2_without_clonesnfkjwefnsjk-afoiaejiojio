//Falcon-180B DATASET v1.0 Category: Fibonacci Sequence Visualizer ; Style: asynchronous
#include <stdio.h>
#include <stdlib.h>
#include <pthread.h>
#include <semaphore.h>
#include <time.h>
#include <sys/time.h>

#define MAX 100
#define NUM_THREADS 10
#define WAIT_TIME 100

int fibonacci[MAX];
int next_fibonacci = 0;

sem_t mutex;
sem_t empty;
sem_t full;

void init() {
    sem_init(&mutex, 0, 1);
    sem_init(&empty, 0, 0);
    sem_init(&full, 0, 0);
}

void print_fibonacci() {
    int i;
    printf("Fibonacci sequence:\n");
    for (i = 0; i < next_fibonacci; i++) {
        printf("%d ", fibonacci[i]);
    }
    printf("\n");
}

void *producer(void *arg) {
    int i;

    for (i = 0; i < 10; i++) {
        sem_wait(&empty);
        sem_wait(&mutex);
        fibonacci[next_fibonacci++] = i;
        printf("Produced %d\n", i);
        sem_post(&mutex);
        sem_post(&full);
        sleep(WAIT_TIME);
    }
}

void *consumer(void *arg) {
    int i;

    for (i = 0; i < 10; i++) {
        sem_wait(&full);
        sem_wait(&mutex);
        printf("Consumed %d\n", fibonacci[--next_fibonacci]);
        sem_post(&mutex);
        sem_post(&empty);
        sleep(WAIT_TIME);
    }
}

int main() {
    int i;
    pthread_t threads[NUM_THREADS];

    init();

    for (i = 0; i < NUM_THREADS; i++) {
        if (i < 5) {
            pthread_create(&threads[i], NULL, producer, (void *)i);
        } else {
            pthread_create(&threads[i], NULL, consumer, (void *)i);
        }
    }

    for (i = 0; i < NUM_THREADS; i++) {
        pthread_join(threads[i], NULL);
    }

    print_fibonacci();

    return 0;
}