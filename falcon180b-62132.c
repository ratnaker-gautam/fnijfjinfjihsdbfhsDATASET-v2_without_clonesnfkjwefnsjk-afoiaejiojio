//Falcon-180B DATASET v1.0 Category: Bitwise operations ; Style: multiplayer
#include <stdio.h>
#include <stdlib.h>
#include <time.h>
#include <string.h>
#include <pthread.h>
#include <semaphore.h>

#define NUM_THREADS 4
#define NUM_OPERATIONS 10000
#define MAX_VALUE 100

int values[NUM_THREADS];
int results[NUM_THREADS];
int finished[NUM_THREADS];
int num_operations[NUM_THREADS];

sem_t mutex;
sem_t finished_sem;

void init_semaphores() {
    sem_init(&mutex, 0, 1);
    sem_init(&finished_sem, 0, 0);
}

void destroy_semaphores() {
    sem_destroy(&mutex);
    sem_destroy(&finished_sem);
}

void *thread_func(void *arg) {
    int tid = *(int *) arg;
    int i;

    for (i = 0; i < NUM_OPERATIONS; i++) {
        sem_wait(&mutex);
        values[tid] = rand() % MAX_VALUE;
        num_operations[tid]++;
        sem_post(&mutex);

        switch (values[tid] % 3) {
            case 0:
                results[tid] += values[tid];
                break;
            case 1:
                results[tid] -= values[tid];
                break;
            case 2:
                results[tid] ^= values[tid];
                break;
        }
    }

    finished[tid] = 1;
    sem_post(&finished_sem);

    return NULL;
}

int main() {
    int i;
    pthread_t threads[NUM_THREADS];
    int thread_args[NUM_THREADS];

    srand(time(NULL));

    init_semaphores();

    for (i = 0; i < NUM_THREADS; i++) {
        thread_args[i] = i;
        pthread_create(&threads[i], NULL, thread_func, &thread_args[i]);
    }

    for (i = 0; i < NUM_THREADS; i++) {
        pthread_join(threads[i], NULL);
    }

    destroy_semaphores();

    printf("Thread %d performed %d operations\n", 0, num_operations[0]);
    printf("Thread %d performed %d operations\n", 1, num_operations[1]);
    printf("Thread %d performed %d operations\n", 2, num_operations[2]);
    printf("Thread %d performed %d operations\n", 3, num_operations[3]);

    return 0;
}