//GPT-4o-mini DATASET v1.0 Category: Threading Library Implementation ; Style: Dennis Ritchie
#include <stdio.h>
#include <stdlib.h>
#include <pthread.h>

#define NUM_THREADS 4
#define ARRAY_SIZE 100

// Structure to hold data for each thread
struct thread_data {
    int thread_id;
    int *array;
    int start_index;
    int end_index;
    long sum;
};

// Function that each thread will run
void *calculate_sum(void *thread_arg) {
    struct thread_data *data = (struct thread_data *) thread_arg;
    long sum = 0;
    for (int i = data->start_index; i < data->end_index; ++i) {
        sum += data->array[i];
    }
    data->sum = sum;
    printf("Thread %d calculated sum from index %d to %d: %ld\n",
           data->thread_id, data->start_index, data->end_index, sum);
    pthread_exit(NULL);
}

int main() {
    pthread_t threads[NUM_THREADS];
    struct thread_data thread_data_array[NUM_THREADS];
    int array[ARRAY_SIZE];
    long total_sum = 0;

    // Initialize the array with integers from 1 to 100
    for (int i = 0; i < ARRAY_SIZE; ++i) {
        array[i] = i + 1;
    }

    // Create threads to calculate sums
    int rc;
    for (int i = 0; i < NUM_THREADS; ++i) {
        thread_data_array[i].thread_id = i;
        thread_data_array[i].array = array;
        thread_data_array[i].start_index = i * (ARRAY_SIZE / NUM_THREADS);
        thread_data_array[i].end_index = (i + 1) * (ARRAY_SIZE / NUM_THREADS);
        
        rc = pthread_create(&threads[i], NULL, calculate_sum, (void *)&thread_data_array[i]);
        if (rc) {
            fprintf(stderr, "Error: Unable to create thread %d, %d\n", i, rc);
            exit(-1);
        }
    }

    // Wait for threads to complete and accumulate the total sum
    for (int i = 0; i < NUM_THREADS; ++i) {
        pthread_join(threads[i], NULL);
        total_sum += thread_data_array[i].sum;
    }

    printf("Total sum calculated: %ld\n", total_sum);
    pthread_exit(NULL);
}