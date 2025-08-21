//Falcon-180B DATASET v1.0 Category: Sorting ; Style: multi-threaded
#include <stdio.h>
#include <stdlib.h>
#include <pthread.h>

#define MAX_SIZE 100

// Struct to hold data and thread id
typedef struct {
    int data;
    int thread_id;
} Data;

// Function to be executed by each thread
void *sort_thread(void *arg) {
    Data *data = (Data *) arg;
    int thread_id = data->thread_id;

    // Sleep for a random amount of time to simulate work
    usleep(rand() % 100000);

    // Sort the data using the thread id as a key
    int sorted_data[MAX_SIZE];
    int count = 0;
    for (int i = 0; i < MAX_SIZE; i++) {
        if (data[i].thread_id == thread_id) {
            sorted_data[count++] = data[i].data;
        }
    }

    // Print the sorted data for this thread
    printf("Thread %d sorted data: ", thread_id);
    for (int i = 0; i < count; i++) {
        printf("%d ", sorted_data[i]);
    }
    printf("\n");

    pthread_exit(0);
}

int main() {
    pthread_t threads[MAX_SIZE];
    Data data[MAX_SIZE];

    // Initialize data with random values
    for (int i = 0; i < MAX_SIZE; i++) {
        data[i].data = rand() % 100;
        data[i].thread_id = i;
    }

    // Create threads and pass data as argument
    for (int i = 0; i < MAX_SIZE; i++) {
        pthread_create(&threads[i], NULL, sort_thread, &data[i]);
    }

    // Join threads
    for (int i = 0; i < MAX_SIZE; i++) {
        pthread_join(threads[i], NULL);
    }

    return 0;
}