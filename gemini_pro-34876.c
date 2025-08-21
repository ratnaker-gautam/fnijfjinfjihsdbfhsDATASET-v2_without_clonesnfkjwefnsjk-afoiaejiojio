//GEMINI-pro DATASET v1.0 Category: Airport Baggage Handling Simulation ; Style: multi-threaded
#include <pthread.h>
#include <stdio.h>
#include <stdlib.h>
#include <unistd.h>

// Define the maximum number of bags that can be handled simultaneously
#define MAX_BAGS 100

// Define the number of threads that will be used to handle the bags
#define NUM_THREADS 4

// Define the mutex that will be used to protect the shared data
pthread_mutex_t mutex;

// Define the condition variable that will be used to signal when there are bags to be handled
pthread_cond_t cond;

// Define the array of bags that will be handled
struct bag {
    int id;
    int weight;
    int destination;
};
struct bag bags[MAX_BAGS];

// Define the index of the next bag to be handled
int next_bag = 0;

// Define the number of bags that have been handled
int num_handled = 0;

// Define the function that will be executed by each thread
void *handle_bags(void *arg) {
    while (1) {
        // Lock the mutex
        pthread_mutex_lock(&mutex);

        // Wait for there to be bags to be handled
        while (next_bag == num_handled) {
            pthread_cond_wait(&cond, &mutex);
        }

        // Get the next bag to be handled
        struct bag bag = bags[next_bag];

        // Increment the index of the next bag to be handled
        next_bag++;

        // Unlock the mutex
        pthread_mutex_unlock(&mutex);

        // Handle the bag
        printf("Handling bag %d, weight %d, destination %d\n", bag.id, bag.weight, bag.destination);

        // Increment the number of bags that have been handled
        num_handled++;
    }

    return NULL;
}

int main() {
    // Initialize the mutex and condition variable
    pthread_mutex_init(&mutex, NULL);
    pthread_cond_init(&cond, NULL);

    // Create the threads
    pthread_t threads[NUM_THREADS];
    for (int i = 0; i < NUM_THREADS; i++) {
        pthread_create(&threads[i], NULL, handle_bags, NULL);
    }

    // Generate the bags
    for (int i = 0; i < MAX_BAGS; i++) {
        bags[i].id = i;
        bags[i].weight = rand() % 100;
        bags[i].destination = rand() % 10;
    }

    // Signal the threads that there are bags to be handled
    pthread_cond_broadcast(&cond);

    // Wait for the threads to finish
    for (int i = 0; i < NUM_THREADS; i++) {
        pthread_join(threads[i], NULL);
    }

    // Destroy the mutex and condition variable
    pthread_mutex_destroy(&mutex);
    pthread_cond_destroy(&cond);

    return 0;
}