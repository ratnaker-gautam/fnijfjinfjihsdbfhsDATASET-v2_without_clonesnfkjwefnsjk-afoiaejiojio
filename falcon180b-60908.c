//Falcon-180B DATASET v1.0 Category: Color Code Converter ; Style: multi-threaded
#include <stdio.h>
#include <stdlib.h>
#include <pthread.h>

// Define the maximum number of threads
#define MAX_THREADS 10

// Define the number of colors to generate
#define NUM_COLORS 1000

// Define the structure for passing data to threads
typedef struct {
    int thread_id;
    int start_index;
    int end_index;
} thread_data;

// Function to generate a color code
void *generate_color_code(void *arg) {
    thread_data *data = (thread_data *) arg;
    int thread_id = data->thread_id;
    int start_index = data->start_index;
    int end_index = data->end_index;

    // Generate color codes
    for (int i = start_index; i <= end_index; i++) {
        printf("Thread %d generated color code #%d\n", thread_id, i);
    }

    return NULL;
}

// Main function to create threads and pass data
int main() {
    pthread_t threads[MAX_THREADS];
    thread_data data[MAX_THREADS];

    // Initialize random seed
    srand(time(NULL));

    // Create threads
    for (int i = 0; i < MAX_THREADS; i++) {
        data[i].thread_id = i;
        data[i].start_index = i * NUM_COLORS / MAX_THREADS;
        data[i].end_index = (i + 1) * NUM_COLORS / MAX_THREADS - 1;

        pthread_create(&threads[i], NULL, generate_color_code, &data[i]);
    }

    // Join threads
    for (int i = 0; i < MAX_THREADS; i++) {
        pthread_join(threads[i], NULL);
    }

    return 0;
}