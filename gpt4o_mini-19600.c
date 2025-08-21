//GPT-4o-mini DATASET v1.0 Category: Performance-Critical Component ; Style: curious
#include <stdio.h>
#include <stdlib.h>
#include <unistd.h>
#include <pthread.h>
#include <time.h>

#define NUM_THREADS 4
#define ARRAY_SIZE 100000
#define MAX_RANDOM 100

// Structure to hold the arguments for thread function
typedef struct {
    int *array;
    int start;
    int end;
    long long sum;
} ThreadData;

// Function for the threads to execute
void *sum_array(void *arg) {
    ThreadData *data = (ThreadData *)arg;
    data->sum = 0;
    for (int i = data->start; i < data->end; i++) {
        data->sum += data->array[i];
    }
    return NULL;
}

// Function to fill the array with random numbers
void fill_array(int *array, int size) {
    srand(time(NULL)); // Seed the random number generator
    for (int i = 0; i < size; i++) {
        array[i] = rand() % MAX_RANDOM; // Fill with random numbers
    }
}

// Main function
int main() {
    // Allocate memory for the array
    int *array = malloc(ARRAY_SIZE * sizeof(int));
    if (array == NULL) {
        perror("Failed to allocate memory for the array");
        return EXIT_FAILURE;
    }

    // Fill the array with random values
    fill_array(array, ARRAY_SIZE);
    
    // Create threads
    pthread_t threads[NUM_THREADS];
    ThreadData thread_data[NUM_THREADS];

    // Calculate the size of each chunk for threads
    int chunk_size = ARRAY_SIZE / NUM_THREADS;

    // Create threads and pass the relevant data
    for (int i = 0; i < NUM_THREADS; i++) {
        thread_data[i].array = array;
        thread_data[i].start = i * chunk_size;
        thread_data[i].end = (i + 1) * chunk_size;
        if (i == NUM_THREADS - 1) {
            thread_data[i].end = ARRAY_SIZE; // Ensure last thread handles the remaining elements
        }
        if (pthread_create(&threads[i], NULL, sum_array, &thread_data[i]) != 0) {
            perror("Failed to create thread");
            free(array);
            return EXIT_FAILURE;
        }
    }

    // Wait for threads to finish and collect sums
    long long total_sum = 0;
    for (int i = 0; i < NUM_THREADS; i++) {
        pthread_join(threads[i], NULL);
        total_sum += thread_data[i].sum;
    }

    // Output the result
    printf("The total sum of the array is: %lld\n", total_sum);

    // Clean up
    free(array);
    return EXIT_SUCCESS;
}