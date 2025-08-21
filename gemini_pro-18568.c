//GEMINI-pro DATASET v1.0 Category: Threading Library Implementation ; Style: beginner-friendly
#include <stdio.h>
#include <stdlib.h>
#include <pthread.h>
#include <unistd.h>

// Define a structure to pass data to the thread
typedef struct thread_data {
    int id;
    int start;
    int end;
} thread_data;

// Function to be executed by the thread
void *thread_function(void *arg) {
    // Extract the data from the argument
    thread_data *data = (thread_data *)arg;

    // Print the thread's ID and the range of numbers it will sum
    printf("Thread %d: Summing numbers from %d to %d\n", data->id, data->start, data->end);

    // Calculate the sum of the numbers in the given range
    int sum = 0;
    for (int i = data->start; i <= data->end; i++) {
        sum += i;
    }

    // Print the sum
    printf("Thread %d: Sum is %d\n", data->id, sum);

    // Free the memory allocated for the thread data
    free(data);

    return NULL;
}

int main() {
    // Define the number of threads to create
    int num_threads = 4;

    // Create an array to store the thread IDs
    pthread_t thread_ids[num_threads];

    // Create an array to store the thread data
    thread_data thread_data_array[num_threads];

    // Initialize the thread data
    for (int i = 0; i < num_threads; i++) {
        thread_data_array[i].id = i;
        thread_data_array[i].start = i * 10 + 1;
        thread_data_array[i].end = (i + 1) * 10;
    }

    // Create the threads
    for (int i = 0; i < num_threads; i++) {
        pthread_create(&thread_ids[i], NULL, thread_function, &thread_data_array[i]);
    }

    // Join the threads
    for (int i = 0; i < num_threads; i++) {
        pthread_join(thread_ids[i], NULL);
    }

    return 0;
}