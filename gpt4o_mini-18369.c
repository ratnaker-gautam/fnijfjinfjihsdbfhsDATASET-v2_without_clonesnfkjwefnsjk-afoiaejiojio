//GPT-4o-mini DATASET v1.0 Category: Electronic Voting System ; Style: multi-threaded
#include <stdio.h>
#include <stdlib.h>
#include <pthread.h>
#include <string.h>

#define NUM_CANDIDATES 3
#define NUM_VOTERS 10

// Global variables to hold votes for each candidate
int votes[NUM_CANDIDATES] = {0}; 
pthread_mutex_t mutex;

// Function to cast a vote for a candidate
void* cast_vote(void* voter_id) {
    int id = *((int*)voter_id);
    int candidate;

    // Simulate voting (random choice of candidate)
    candidate = rand() % NUM_CANDIDATES;

    // Lock mutex for thread safety
    pthread_mutex_lock(&mutex);
    votes[candidate]++;
    printf("Voter %d voted for Candidate %d\n", id, candidate + 1);
    pthread_mutex_unlock(&mutex);

    return NULL;
}

int main() {
    pthread_t voters[NUM_VOTERS];
    int voter_ids[NUM_VOTERS];
    
    // Initialize the random number generator
    srand(time(NULL));

    // Initialize the mutex
    pthread_mutex_init(&mutex, NULL);

    // Create threads for voters
    for (int i = 0; i < NUM_VOTERS; i++) {
        voter_ids[i] = i + 1; // Set voter ID
        pthread_create(&voters[i], NULL, cast_vote, (void*)&voter_ids[i]);
    }

    // Wait for all threads to finish
    for (int i = 0; i < NUM_VOTERS; i++) {
        pthread_join(voters[i], NULL);
    }

    // Display the results
    printf("\nVoting Results:\n");
    for (int i = 0; i < NUM_CANDIDATES; i++) {
        printf("Candidate %d received %d votes\n", i + 1, votes[i]);
    }

    // Clean up mutex
    pthread_mutex_destroy(&mutex);
    
    return 0;
}