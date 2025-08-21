//GPT-4o-mini DATASET v1.0 Category: Performance-Critical Component ; Style: paranoid
#include <stdio.h>
#include <stdlib.h>
#include <pthread.h>
#include <time.h>
#include <unistd.h>

#define NUM_THREADS 4
#define ARRAY_SIZE 1000000
#define THRESHOLD 100

int shared_array[ARRAY_SIZE];
pthread_mutex_t lock;

void generate_random_numbers() {
    srand(time(NULL));
    for (int i = 0; i < ARRAY_SIZE; i++) {
        shared_array[i] = rand() % 100;
    }
}

void *compute_sum(void *threadid) {
    long tid = (long)threadid;
    int local_sum = 0;

    for (int i = tid * (ARRAY_SIZE / NUM_THREADS); 
                 i < (tid + 1) * (ARRAY_SIZE / NUM_THREADS); 
                 i++) {
        if (shared_array[i] > THRESHOLD) {
            pthread_mutex_lock(&lock);
            local_sum += shared_array[i];
            pthread_mutex_unlock(&lock);
        }
    }

    printf("Thread %ld: Local Sum = %d\n", tid, local_sum);
    return (void *)(long)local_sum;
}

int main() {
    pthread_t threads[NUM_THREADS];
    pthread_mutex_init(&lock, NULL);
    
    printf("Generating random numbers...\n");
    generate_random_numbers();

    printf("Starting threads to compute the sum of elements greater than %d\n", THRESHOLD);
    
    for (long i = 0; i < NUM_THREADS; i++) {
        if (pthread_create(&threads[i], NULL, compute_sum, (void *)i) != 0) {
            perror("Failed to create thread");
            exit(EXIT_FAILURE);
        }
    }

    int total_sum = 0;
    for (long i = 0; i < NUM_THREADS; i++) {
        void *status;
        pthread_join(threads[i], &status);
        total_sum += (long)status;
    }

    printf("Total Sum of elements greater than %d: %d\n", THRESHOLD, total_sum);
    
    pthread_mutex_destroy(&lock);
    return 0;
}