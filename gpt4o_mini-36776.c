//GPT-4o-mini DATASET v1.0 Category: Performance-Critical Component ; Style: multi-threaded
#include <stdio.h>
#include <stdlib.h>
#include <pthread.h>
#include <unistd.h>
#include <time.h>

#define NUM_THREADS 4
#define NUM_ITERATIONS 1000000

typedef struct {
    int thread_id;
    long long sum;
} ThreadData;

pthread_mutex_t mutex;
long long global_sum = 0;

void* calculate_sum(void* arg) {
    ThreadData* data = (ThreadData*)arg;
    long long local_sum = 0;

    for (int i = 0; i < NUM_ITERATIONS; i++) {
        local_sum += data->thread_id;  // Just a simplistic operation simulating work
    }

    pthread_mutex_lock(&mutex);
    global_sum += local_sum;
    pthread_mutex_unlock(&mutex);

    printf("Thread %d completed. Local sum: %lld\n", data->thread_id, local_sum);
    return NULL;
}

int main() {
    pthread_t threads[NUM_THREADS];
    ThreadData thread_data[NUM_THREADS];
    int rc;

    pthread_mutex_init(&mutex, NULL);
    clock_t start_time = clock();

    for (int i = 0; i < NUM_THREADS; i++) {
        thread_data[i].thread_id = i;
        thread_data[i].sum = 0;  // This is actually not used but left for illustration
        
        rc = pthread_create(&threads[i], NULL, calculate_sum, (void*)&thread_data[i]);
        if (rc) {
            fprintf(stderr, "Error creating thread %d: %d\n", i, rc);
            exit(EXIT_FAILURE);
        }
    }

    for (int i = 0; i < NUM_THREADS; i++) {
        pthread_join(threads[i], NULL);
    }

    clock_t end_time = clock();
    
    printf("Global sum: %lld\n", global_sum);
    printf("Elapsed time: %.3f seconds\n", (double)(end_time - start_time) / CLOCKS_PER_SEC);

    pthread_mutex_destroy(&mutex);
    return 0;
}