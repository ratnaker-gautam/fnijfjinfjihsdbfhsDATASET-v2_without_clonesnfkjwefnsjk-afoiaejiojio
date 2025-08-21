//Falcon-180B DATASET v1.0 Category: Threading Library Implementation ; Style: Linus Torvalds
#include <stdio.h>
#include <stdlib.h>
#include <pthread.h>
#include <semaphore.h>
#include <time.h>

#define NUM_THREADS 10
#define MAX_COUNT 1000000

int count = 0;
sem_t mutex;

void init_mutex() {
    sem_init(&mutex, 0, 1);
}

void* thread_func(void* arg) {
    int id = *(int*) arg;
    printf("Thread %d started\n", id);

    for (int i = 0; i < MAX_COUNT; ++i) {
        sem_wait(&mutex);
        ++count;
        printf("Thread %d incremented count to %d\n", id, count);
        sem_post(&mutex);

        if (count % 10000 == 0) {
            printf("Thread %d yielded after %d iterations\n", id, i + 1);
            sleep(1);
        }
    }

    printf("Thread %d finished\n", id);
    return NULL;
}

int main() {
    pthread_t threads[NUM_THREADS];
    int ids[NUM_THREADS];

    init_mutex();

    for (int i = 0; i < NUM_THREADS; ++i) {
        ids[i] = i;
        pthread_create(&threads[i], NULL, thread_func, &ids[i]);
    }

    for (int i = 0; i < NUM_THREADS; ++i) {
        pthread_join(threads[i], NULL);
    }

    printf("Final count: %d\n", count);
    return 0;
}