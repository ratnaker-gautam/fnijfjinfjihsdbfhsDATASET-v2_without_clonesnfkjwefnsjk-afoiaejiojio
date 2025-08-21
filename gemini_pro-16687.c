//GEMINI-pro DATASET v1.0 Category: Electronic Voting System ; Style: multi-threaded
#include <stdio.h>
#include <stdlib.h>
#include <pthread.h>

// Define the number of candidates and voters
#define NUM_CANDIDATES 5
#define NUM_VOTERS 100

// Define the mutex and condition variable
pthread_mutex_t mutex = PTHREAD_MUTEX_INITIALIZER;
pthread_cond_t cond = PTHREAD_COND_INITIALIZER;

// Define the candidate and voter structs
typedef struct {
    int id;
    char *name;
    int votes;
} Candidate;

typedef struct {
    int id;
    int candidate_id;
} Voter;

// Create an array of candidates
Candidate candidates[NUM_CANDIDATES] = {
    {1, "John Smith", 0},
    {2, "Jane Doe", 0},
    {3, "Bob Jones", 0},
    {4, "Alice Miller", 0},
    {5, "Tom Green", 0}
};

// Create an array of voters
Voter voters[NUM_VOTERS];

// Create a thread function for each voter
void *voter_thread(void *arg) {
    // Get the voter's ID
    int voter_id = *(int *)arg;

    // Acquire the mutex
    pthread_mutex_lock(&mutex);

    // Wait for the voter's turn to vote
    while (voters[voter_id].candidate_id == -1) {
        pthread_cond_wait(&cond, &mutex);
    }

    // Get the voter's candidate ID
    int candidate_id = voters[voter_id].candidate_id;

    // Increment the candidate's vote count
    candidates[candidate_id - 1].votes++;

    // Signal that the voter has finished voting
    pthread_cond_signal(&cond);

    // Release the mutex
    pthread_mutex_unlock(&mutex);

    return NULL;
}

int main() {
    // Initialize the voters
    for (int i = 0; i < NUM_VOTERS; i++) {
        voters[i].id = i;
        voters[i].candidate_id = -1;
    }

    // Create the voter threads
    pthread_t voter_threads[NUM_VOTERS];
    for (int i = 0; i < NUM_VOTERS; i++) {
        pthread_create(&voter_threads[i], NULL, voter_thread, &voters[i].id);
    }

    // Get the voter's candidate IDs
    for (int i = 0; i < NUM_VOTERS; i++) {
        // Acquire the mutex
        pthread_mutex_lock(&mutex);

        // Wait for the voter to finish voting
        while (voters[i].candidate_id == -1) {
            pthread_cond_wait(&cond, &mutex);
        }

        // Release the mutex
        pthread_mutex_unlock(&mutex);
    }

    // Print the results
    for (int i = 0; i < NUM_CANDIDATES; i++) {
        printf("Candidate %d (%s): %d votes\n", candidates[i].id, candidates[i].name, candidates[i].votes);
    }

    return 0;
}