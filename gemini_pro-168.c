//GEMINI-pro DATASET v1.0 Category: Electronic Voting System ; Style: multi-threaded
#include <pthread.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

// Define the number of candidates
#define NUM_CANDIDATES 5

// Define the maximum number of votes per candidate
#define MAX_VOTES 100

// Define the mutex for protecting the shared data
pthread_mutex_t mutex = PTHREAD_MUTEX_INITIALIZER;

// Define the condition variable for waiting for all threads to finish
pthread_cond_t cond = PTHREAD_COND_INITIALIZER;

// Define the shared data structure
struct shared_data {
    int votes[NUM_CANDIDATES];
    int num_voters;
    int num_threads;
};

// Define the thread function
void *thread_function(void *arg) {
    // Get the shared data structure
    struct shared_data *shared_data = (struct shared_data *)arg;

    // Lock the mutex
    pthread_mutex_lock(&mutex);

    // Increment the number of voters
    shared_data->num_voters++;

    // Unlock the mutex
    pthread_mutex_unlock(&mutex);

    // Cast a random vote
    int candidate = rand() % NUM_CANDIDATES;
    shared_data->votes[candidate]++;

    // Lock the mutex
    pthread_mutex_lock(&mutex);

    // Decrement the number of threads
    shared_data->num_threads--;

    // If this is the last thread, signal the condition variable
    if (shared_data->num_threads == 0) {
        pthread_cond_signal(&cond);
    }

    // Unlock the mutex
    pthread_mutex_unlock(&mutex);

    return NULL;
}

int main() {
    // Create the shared data structure
    struct shared_data shared_data;
    memset(&shared_data, 0, sizeof(shared_data));

    // Initialize the random number generator
    srand(time(NULL));

    // Create the threads
    pthread_t threads[NUM_CANDIDATES];
    for (int i = 0; i < NUM_CANDIDATES; i++) {
        pthread_create(&threads[i], NULL, thread_function, &shared_data);
    }

    // Wait for all threads to finish
    pthread_mutex_lock(&mutex);
    while (shared_data.num_threads > 0) {
        pthread_cond_wait(&cond, &mutex);
    }
    pthread_mutex_unlock(&mutex);

    // Print the results
    for (int i = 0; i < NUM_CANDIDATES; i++) {
        printf("Candidate %d received %d votes.\n", i + 1, shared_data.votes[i]);
    }

    return 0;
}