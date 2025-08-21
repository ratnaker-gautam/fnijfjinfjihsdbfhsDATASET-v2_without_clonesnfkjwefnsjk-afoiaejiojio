//GPT-4o-mini DATASET v1.0 Category: Performance-Critical Component ; Style: decentralized
#include <stdio.h>
#include <stdlib.h>
#include <pthread.h>
#include <time.h>

#define ARRAY_SIZE 1000000
#define NUM_THREADS 8

int array[ARRAY_SIZE];
long long results[NUM_THREADS] = {0};

// Structure to hold thread data
typedef struct {
    int thread_id;
    int num_threads;
} ThreadData;

void* sum_array(void* arg) {
    ThreadData* data = (ThreadData*)arg;
    int thread_id = data->thread_id;
    int num_threads = data->num_threads;

    long long sum = 0;
    int start = thread_id * (ARRAY_SIZE / num_threads);
    int end = (thread_id + 1) * (ARRAY_SIZE / num_threads);

    for (int i = start; i < end; i++) {
        sum += array[i];
    }

    results[thread_id] = sum;
    return NULL;
}

void initialize_array(int size) {
    srand(time(NULL));
    for (int i = 0; i < size; i++) {
        array[i] = rand() % 100; // Random numbers between 0 and 99
    }
}

long long calculate_total_sum(int num_threads) {
    pthread_t threads[num_threads];
    ThreadData thread_data[num_threads];

    for (int i = 0; i < num_threads; i++) {
        thread_data[i].thread_id = i;
        thread_data[i].num_threads = num_threads;
        pthread_create(&threads[i], NULL, sum_array, (void*)&thread_data[i]);
    }

    for (int i = 0; i < num_threads; i++) {
        pthread_join(threads[i], NULL);
    }

    long long total_sum = 0;
    for (int i = 0; i < num_threads; i++) {
        total_sum += results[i];
    }

    return total_sum;
}

int main() {
    initialize_array(ARRAY_SIZE);

    printf("Calculating sum of array with %d elements using %d threads...\n", ARRAY_SIZE, NUM_THREADS);

    clock_t start_time = clock();
    long long total_sum = calculate_total_sum(NUM_THREADS);
    clock_t end_time = clock();

    double time_taken = ((double)(end_time - start_time)) / CLOCKS_PER_SEC;
    
    printf("Total Sum: %lld\n", total_sum);
    printf("Time taken to calculate the sum: %f seconds\n", time_taken);
    
    return 0;
}