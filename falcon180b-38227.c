//Falcon-180B DATASET v1.0 Category: Threading Library Implementation ; Style: ultraprecise
#include <stdio.h>
#include <stdlib.h>
#include <pthread.h>
#include <semaphore.h>
#include <unistd.h>

#define NUM_THREADS 5

struct thread_data {
    int thread_id;
    int sum;
};

sem_t lock;

void *thread_function(void *arg) {
    struct thread_data *data = arg;
    int i;

    for (i = 0; i < 10000; i++) {
        sem_wait(&lock);
        data->sum += i;
        sem_post(&lock);
    }

    return NULL;
}

int main() {
    pthread_t threads[NUM_THREADS];
    struct thread_data data[NUM_THREADS];
    int i;

    sem_init(&lock, 0, 1);

    for (i = 0; i < NUM_THREADS; i++) {
        data[i].thread_id = i + 1;
        data[i].sum = 0;
        pthread_create(&threads[i], NULL, thread_function, &data[i]);
    }

    for (i = 0; i < NUM_THREADS; i++) {
        pthread_join(threads[i], NULL);
    }

    printf("Thread 1 sum: %d\n", data[0].sum);
    printf("Thread 2 sum: %d\n", data[1].sum);
    printf("Thread 3 sum: %d\n", data[2].sum);
    printf("Thread 4 sum: %d\n", data[3].sum);
    printf("Thread 5 sum: %d\n", data[4].sum);

    return 0;
}