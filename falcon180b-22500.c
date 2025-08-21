//Falcon-180B DATASET v1.0 Category: Benchmarking ; Style: asynchronous
#include <stdio.h>
#include <stdlib.h>
#include <pthread.h>
#include <time.h>

#define NUM_THREADS 4
#define NUM_ITERATIONS 10000

int shared_data = 0;
pthread_mutex_t mutex = PTHREAD_MUTEX_INITIALIZER;

void *thread_function(void *arg) {
    int thread_num = *(int *) arg;
    int i;

    for (i = 0; i < NUM_ITERATIONS; ++i) {
        pthread_mutex_lock(&mutex);
        ++shared_data;
        printf("Thread %d incremented shared_data to %d\n", thread_num, shared_data);
        pthread_mutex_unlock(&mutex);
    }

    return NULL;
}

int main() {
    pthread_t threads[NUM_THREADS];
    int i;
    struct timespec start_time, end_time;

    srand(time(NULL));

    for (i = 0; i < NUM_THREADS; ++i) {
        pthread_create(&threads[i], NULL, thread_function, (void *) &i);
    }

    for (i = 0; i < NUM_THREADS; ++i) {
        pthread_join(threads[i], NULL);
    }

    clock_gettime(CLOCK_REALTIME, &start_time);
    for (i = 0; i < NUM_THREADS; ++i) {
        pthread_create(&threads[i], NULL, thread_function, (void *) &i);
    }

    clock_gettime(CLOCK_REALTIME, &end_time);
    long long elapsed_time_ns = (end_time.tv_sec - start_time.tv_sec) * 1000000000LL + (end_time.tv_nsec - start_time.tv_nsec);

    printf("Total execution time: %lld ns\n", elapsed_time_ns);

    return 0;
}