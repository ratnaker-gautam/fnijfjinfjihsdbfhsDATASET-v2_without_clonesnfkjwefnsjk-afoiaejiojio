//GEMINI-pro DATASET v1.0 Category: Movie Rating System ; Style: multi-threaded
#include <stdio.h>
#include <stdlib.h>
#include <pthread.h>

// Define the movie rating system
#define MOVIE_RATING_SYSTEM "PG-13"

// Define the number of threads to use
#define NUM_THREADS 4

// Define the thread data structure
typedef struct thread_data {
    int start;
    int end;
} thread_data;

// Define the thread function
void *thread_function(void *arg) {
    // Get the thread data
    thread_data *data = (thread_data *)arg;

    // Loop through the movies and rate them
    for (int i = data->start; i < data->end; i++) {
        printf("Movie %d: %s\n", i, MOVIE_RATING_SYSTEM);
    }

    // Return NULL to indicate success
    return NULL;
}

// Main function
int main() {
    // Create the thread pool
    pthread_t threads[NUM_THREADS];

    // Create the thread data
    thread_data data[NUM_THREADS];

    // Divide the work among the threads
    int chunk_size = 100 / NUM_THREADS;
    for (int i = 0; i < NUM_THREADS; i++) {
        data[i].start = i * chunk_size;
        data[i].end = (i + 1) * chunk_size;
    }

    // Create the threads
    for (int i = 0; i < NUM_THREADS; i++) {
        pthread_create(&threads[i], NULL, thread_function, &data[i]);
    }

    // Join the threads
    for (int i = 0; i < NUM_THREADS; i++) {
        pthread_join(threads[i], NULL);
    }

    return 0;
}