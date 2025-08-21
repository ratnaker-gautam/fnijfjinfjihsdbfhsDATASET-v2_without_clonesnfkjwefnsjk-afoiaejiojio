//GPT-4o-mini DATASET v1.0 Category: Performance-Critical Component ; Style: grateful
#include <stdio.h>
#include <stdlib.h>
#include <time.h>
#include <pthread.h>

#define SIZE 1000000
#define NUM_THREADS 4

int array[SIZE];
long long sum = 0;
pthread_mutex_t mutex;

void* calculate_sum(void* arg) {
    int thread_id = *((int*)arg);
    long long local_sum = 0;
    int chunk_size = SIZE / NUM_THREADS;
    int start = thread_id * chunk_size;
    int end = (thread_id == NUM_THREADS - 1) ? SIZE : start + chunk_size;

    for (int i = start; i < end; i++) {
        local_sum += array[i];
    }

    pthread_mutex_lock(&mutex);
    sum += local_sum;
    pthread_mutex_unlock(&mutex);

    return NULL;
}

void initialize_array() {
    for (int i = 0; i < SIZE; i++) {
        array[i] = rand() % 100;
    }
}

int main() {
    srand(time(NULL));
    initialize_array();

    pthread_t threads[NUM_THREADS];
    int thread_ids[NUM_THREADS];
    pthread_mutex_init(&mutex, NULL);

    for (int i = 0; i < NUM_THREADS; i++) {
        thread_ids[i] = i;
        if (pthread_create(&threads[i], NULL, calculate_sum, (void*)&thread_ids[i])) {
            fprintf(stderr, "Error creating thread %d\n", i);
            return 1;
        }
    }

    for (int i = 0; i < NUM_THREADS; i++) {
        if (pthread_join(threads[i], NULL)) {
            fprintf(stderr, "Error joining thread %d\n", i);
            return 2;
        }
    }

    pthread_mutex_destroy(&mutex);

    printf("The sum of the array is: %lld\n", sum);
    return 0;
}