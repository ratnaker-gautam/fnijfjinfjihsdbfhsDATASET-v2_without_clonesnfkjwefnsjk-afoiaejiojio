//GPT-4o-mini DATASET v1.0 Category: Performance-Critical Component ; Style: imaginative
#include <stdio.h>
#include <stdlib.h>
#include <pthread.h>
#include <time.h>

#define NUM_THREADS 4
#define ARRAY_SIZE 1000000

int global_array[ARRAY_SIZE];
long long results[NUM_THREADS] = {0};

// Function to fill the array with random integers
void fill_array() {
    srand(time(NULL));
    for (int i = 0; i < ARRAY_SIZE; i++) {
        global_array[i] = rand() % 100;
    }
}

// Structure to hold parameters for each thread
typedef struct {
    int thread_id;
    int start_index;
    int end_index;
} thread_data_t;

// Function to sum a section of the array
void* sum_array_section(void* arg) {
    thread_data_t* data = (thread_data_t*) arg;
    long long sum = 0;

    for (int i = data->start_index; i < data->end_index; i++) {
        sum += global_array[i];
    }

    results[data->thread_id] = sum;
    pthread_exit(NULL);
}

int main() {
    pthread_t threads[NUM_THREADS];
    thread_data_t thread_data[NUM_THREADS];
    int rc;

    // Fill the global array with random values
    fill_array();

    // Divide work among threads
    int section_size = ARRAY_SIZE / NUM_THREADS;

    for (int i = 0; i < NUM_THREADS; i++) {
        thread_data[i].thread_id = i;
        thread_data[i].start_index = i * section_size;
        thread_data[i].end_index = (i + 1) * section_size;

        // Create threads
        rc = pthread_create(&threads[i], NULL, sum_array_section, (void*) &thread_data[i]);
        if (rc) {
            fprintf(stderr, "Error: unable to create thread %d, %d\n", i, rc);
            exit(-1);
        }
    }

    // Wait for all threads to finish
    for (int i = 0; i < NUM_THREADS; i++) {
        pthread_join(threads[i], NULL);
    }

    // Combine results from all threads
    long long total_sum = 0;
    for (int i = 0; i < NUM_THREADS; i++) {
        total_sum += results[i];
    }

    // Print the total sum
    printf("Total sum of array: %lld\n", total_sum);

    // Clean up and exit
    pthread_exit(NULL);
    return 0;
}