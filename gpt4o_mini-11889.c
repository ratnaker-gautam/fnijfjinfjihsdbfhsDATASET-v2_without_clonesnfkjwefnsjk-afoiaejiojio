//GPT-4o-mini DATASET v1.0 Category: Performance-Critical Component ; Style: future-proof
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <pthread.h>
#include <time.h>

#define ARRAY_SIZE 100000
#define NUM_THREADS 4

struct ThreadData {
    int thread_id;
    int *array;
    int start_index;
    int end_index;
    long long sum;
};

// Function prototype
void* sum_array(void* arg);
void initialize_array(int* array, int size);
long long calculate_total_sum(int* array, int size);
void validate_results(long long expected, long long actual);

int main() {
    int array[ARRAY_SIZE];
    pthread_t threads[NUM_THREADS];
    struct ThreadData thread_data[NUM_THREADS];
    long long total_sum = 0;

    // Initialize the array with random numbers
    initialize_array(array, ARRAY_SIZE);
    
    // Determine the size of each partition
    int partition_size = ARRAY_SIZE / NUM_THREADS;

    // Create threads to sum the array in parallel
    for (int i = 0; i < NUM_THREADS; i++) {
        thread_data[i].thread_id = i;
        thread_data[i].array = array;
        thread_data[i].start_index = i * partition_size;
        thread_data[i].end_index = (i + 1) * partition_size;
        thread_data[i].sum = 0;

        pthread_create(&threads[i], NULL, sum_array, (void*)&thread_data[i]);
    }

    // Wait for all threads to complete
    for (int i = 0; i < NUM_THREADS; i++) {
        pthread_join(threads[i], NULL);
        total_sum += thread_data[i].sum; // Aggregate results
    }

    // Validate the result
    long long expected_sum = calculate_total_sum(array, ARRAY_SIZE);
    validate_results(expected_sum, total_sum);
    
    printf("Total sum calculated using threads: %lld\n", total_sum);
    printf("Expected sum: %lld\n", expected_sum);

    return 0;
}

// Function to sum a portion of the array
void* sum_array(void* arg) {
    struct ThreadData *data = (struct ThreadData*) arg;
    long long sum = 0;

    for (int i = data->start_index; i < data->end_index; i++) {
        sum += data->array[i];
    }

    data->sum = sum; // Store the result
    pthread_exit(NULL); // Exit thread
}

// Function to initialize the array with random integers
void initialize_array(int* array, int size) {
    srand(time(NULL)); // Seed for random generation
    for (int i = 0; i < size; i++) {
        array[i] = rand() % 100; // Random numbers between 0 and 99
    }
}

// Function to calculate the total sum of the array sequentially
long long calculate_total_sum(int* array, int size) {
    long long sum = 0;
    for (int i = 0; i < size; i++) {
        sum += array[i];
    }
    return sum;
}

// Function to validate the calculated sum against the expected sum
void validate_results(long long expected, long long actual) {
    if (expected == actual) {
        printf("Validation successful! The sums match.\n");
    } else {
        printf("Validation failed! Expected: %lld, Actual: %lld\n", expected, actual);
        exit(EXIT_FAILURE); // Exit with failure if the sums do not match
    }
}