//Falcon-180B DATASET v1.0 Category: System boot optimizer ; Style: multiplayer
#include <stdio.h>
#include <stdlib.h>
#include <pthread.h>
#include <semaphore.h>
#include <unistd.h>

#define NUM_THREADS 4

int count = 0;
int finished = 0;

sem_t mutex;
sem_t finished_sem;

void* thread_func(void* arg) {
    int id = *(int*) arg;
    printf("Thread %d started\n", id);

    sem_wait(&mutex);
    count++;
    if (count == NUM_THREADS) {
        printf("All threads have started\n");
        sem_post(&finished_sem);
    }
    sem_post(&mutex);

    sleep(1);
    printf("Thread %d finished\n", id);
    return NULL;
}

int main() {
    pthread_t threads[NUM_THREADS];
    int ids[NUM_THREADS] = {1, 2, 3, 4};

    sem_init(&mutex, 0, 1);
    sem_init(&finished_sem, 0, 0);

    for (int i = 0; i < NUM_THREADS; i++) {
        pthread_create(&threads[i], NULL, thread_func, &ids[i]);
    }

    for (int i = 0; i < NUM_THREADS; i++) {
        pthread_join(threads[i], NULL);
    }

    sem_destroy(&mutex);
    sem_destroy(&finished_sem);

    return 0;
}