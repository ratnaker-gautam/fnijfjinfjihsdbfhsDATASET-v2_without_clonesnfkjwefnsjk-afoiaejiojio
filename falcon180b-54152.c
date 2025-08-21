//Falcon-180B DATASET v1.0 Category: Threading Library Implementation ; Style: romantic
#include <stdio.h>
#include <stdlib.h>
#include <pthread.h>

// Define the number of threads we want to create
#define NUM_THREADS 10

// Define the stack size for each thread
#define STACK_SIZE 1024

// Define the structure for our thread data
typedef struct {
    int thread_id;
    char *message;
} thread_data_t;

// Function to be executed by each thread
void *print_message(void *arg) {
    thread_data_t *data = (thread_data_t *) arg;
    printf("Thread %d says: %s\n", data->thread_id, data->message);
    return NULL;
}

int main() {
    // Array to hold our thread IDs
    pthread_t threads[NUM_THREADS];

    // Array to hold our thread data
    thread_data_t thread_data[NUM_THREADS];

    // Initialize our random number generator
    srand(time(NULL));

    // Populate our thread data array
    for (int i = 0; i < NUM_THREADS; i++) {
        thread_data[i].thread_id = i + 1; // Thread IDs start at 1
        char love_message[32]; // Love messages are short and sweet
        sprintf(love_message, "I love you, thread %d!", i + 1);
        thread_data[i].message = strdup(love_message); // Duplicate the message so each thread has its own copy
    }

    // Create our threads
    for (int i = 0; i < NUM_THREADS; i++) {
        pthread_create(&threads[i], NULL, print_message, &thread_data[i]);
    }

    // Join our threads
    for (int i = 0; i < NUM_THREADS; i++) {
        pthread_join(threads[i], NULL);
    }

    return 0;
}