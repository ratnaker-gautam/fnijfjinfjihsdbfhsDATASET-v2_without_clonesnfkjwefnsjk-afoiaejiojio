//Falcon-180B DATASET v1.0 Category: Threading Library Implementation ; Style: rigorous
#include <stdio.h>
#include <stdlib.h>
#include <pthread.h>

// Define the maximum number of threads
#define MAX_THREADS 10

// Define the size of the shared data array
#define ARRAY_SIZE 100

// Define the shared data array
int shared_data[ARRAY_SIZE];

// Define the mutex for the shared data array
pthread_mutex_t mutex = PTHREAD_MUTEX_INITIALIZER;

// Define the thread structure
struct thread_data {
    int id;
    int start_index;
    int end_index;
};

// Define the thread function
void* thread_function(void* arg) {
    struct thread_data* data = arg;
    int start_index = data->start_index;
    int end_index = data->end_index;

    // Calculate the total sum of the elements in the shared data array
    int sum = 0;
    for (int i = start_index; i <= end_index; i++) {
        sum += shared_data[i];
    }

    // Print the total sum and the thread ID
    printf("Thread %d calculated the sum of elements in the range [%d, %d]: %d\n", data->id, start_index, end_index, sum);

    return NULL;
}

int main() {
    // Initialize the shared data array
    for (int i = 0; i < ARRAY_SIZE; i++) {
        shared_data[i] = i;
    }

    // Create the threads
    pthread_t threads[MAX_THREADS];
    struct thread_data thread_data[MAX_THREADS];
    int num_threads = 0;

    // Get the number of threads from the user
    printf("Enter the number of threads (up to %d): ", MAX_THREADS);
    scanf("%d", &num_threads);

    // Create the threads
    for (int i = 0; i < num_threads; i++) {
        int start_index = i * (ARRAY_SIZE / num_threads);
        int end_index = (i == num_threads - 1)? ARRAY_SIZE - 1 : (i + 1) * (ARRAY_SIZE / num_threads) - 1;
        thread_data[i].id = i;
        thread_data[i].start_index = start_index;
        thread_data[i].end_index = end_index;
        pthread_create(&threads[i], NULL, thread_function, &thread_data[i]);
    }

    // Join the threads
    for (int i = 0; i < num_threads; i++) {
        pthread_join(threads[i], NULL);
    }

    return 0;
}