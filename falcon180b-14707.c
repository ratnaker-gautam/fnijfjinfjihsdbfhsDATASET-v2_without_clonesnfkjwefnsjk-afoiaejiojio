//Falcon-180B DATASET v1.0 Category: Performance-Critical Component ; Style: calm
#include <stdio.h>
#include <stdlib.h>
#include <pthread.h>
#include <semaphore.h>
#include <time.h>

#define NUM_THREADS 10
#define NUM_ITERATIONS 10000

typedef struct {
    int thread_id;
    int start_iteration;
    int end_iteration;
} thread_data_t;

sem_t mutex;

void *thread_function(void *data) {
    thread_data_t *thread_data = (thread_data_t *) data;
    int thread_id = thread_data->thread_id;
    int start_iteration = thread_data->start_iteration;
    int end_iteration = thread_data->end_iteration;

    for (int i = start_iteration; i <= end_iteration; i++) {
        sem_wait(&mutex);
        printf("Thread %d is working on iteration %d\n", thread_id, i);
        sleep(1); // Simulate some work
        sem_post(&mutex);
    }

    return NULL;
}

int main() {
    pthread_t threads[NUM_THREADS];
    thread_data_t thread_data[NUM_THREADS];
    int iterations_per_thread = NUM_ITERATIONS / NUM_THREADS;

    sem_init(&mutex, 0, 1);

    for (int i = 0; i < NUM_THREADS; i++) {
        thread_data[i].thread_id = i + 1;
        thread_data[i].start_iteration = i * iterations_per_thread + 1;
        thread_data[i].end_iteration = (i == NUM_THREADS - 1)? NUM_ITERATIONS : (i + 1) * iterations_per_thread;
        pthread_create(&threads[i], NULL, thread_function, &thread_data[i]);
    }

    for (int i = 0; i < NUM_THREADS; i++) {
        pthread_join(threads[i], NULL);
    }

    sem_destroy(&mutex);

    return 0;
}