//Falcon-180B DATASET v1.0 Category: Performance-Critical Component ; Style: complete
#include <stdio.h>
#include <stdlib.h>
#include <time.h>
#include <pthread.h>
#include <semaphore.h>

#define NUM_THREADS 10
#define NUM_ITERATIONS 1000000

typedef struct {
    int id;
    int sum;
} thread_data_t;

sem_t mutex;

void* thread_func(void* arg) {
    thread_data_t* data = (thread_data_t*) arg;
    int i;

    for (i = 0; i < NUM_ITERATIONS; i++) {
        sem_wait(&mutex);
        data->sum += i;
        sem_post(&mutex);
    }

    pthread_exit(0);
}

int main() {
    pthread_t threads[NUM_THREADS];
    thread_data_t data[NUM_THREADS];
    int i;
    struct timespec start_time, end_time;

    sem_init(&mutex, 0, 1);

    for (i = 0; i < NUM_THREADS; i++) {
        data[i].id = i;
        data[i].sum = 0;
        pthread_create(&threads[i], NULL, thread_func, &data[i]);
    }

    for (i = 0; i < NUM_THREADS; i++) {
        pthread_join(threads[i], NULL);
    }

    clock_gettime(CLOCK_REALTIME, &start_time);
    double start_sec = start_time.tv_sec + start_time.tv_nsec / 1000000000.0;

    clock_gettime(CLOCK_REALTIME, &end_time);
    double end_sec = end_time.tv_sec + end_time.tv_nsec / 1000000000.0;

    double elapsed_time = end_sec - start_sec;

    printf("Elapsed time: %f seconds\n", elapsed_time);

    return 0;
}