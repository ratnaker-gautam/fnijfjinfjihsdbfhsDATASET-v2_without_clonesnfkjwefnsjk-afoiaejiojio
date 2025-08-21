//Falcon-180B DATASET v1.0 Category: System boot optimizer ; Style: multi-threaded
#include <stdio.h>
#include <stdlib.h>
#include <pthread.h>
#include <semaphore.h>
#include <time.h>
#include <sys/time.h>
#include <math.h>

#define NUM_THREADS 4
#define NUM_ITERATIONS 1000000

int count = 0;
int done = 0;

sem_t mutex;
sem_t done_sem;

void *thread_func(void *arg) {
    int id = *(int *) arg;
    int start = id * (NUM_ITERATIONS / NUM_THREADS);
    int end = (id == NUM_THREADS - 1)? NUM_ITERATIONS : (id + 1) * (NUM_ITERATIONS / NUM_THREADS);

    for (int i = start; i < end; i++) {
        sem_wait(&mutex);
        count++;
        sem_post(&mutex);
    }

    printf("Thread %d done counting from %d to %d\n", id, start, end);

    sem_post(&done_sem);
}

int main() {
    pthread_t threads[NUM_THREADS];
    int ids[NUM_THREADS];

    sem_init(&mutex, 0, 1);
    sem_init(&done_sem, 0, 0);

    srand(time(NULL));

    for (int i = 0; i < NUM_THREADS; i++) {
        ids[i] = i;
        pthread_create(&threads[i], NULL, thread_func, &ids[i]);
    }

    for (int i = 0; i < NUM_THREADS; i++) {
        pthread_join(threads[i], NULL);
    }

    printf("Total count: %d\n", count);

    return 0;
}