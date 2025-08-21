//GPT-4o-mini DATASET v1.0 Category: Electronic Voting System ; Style: multi-threaded
#include <stdio.h>
#include <pthread.h>
#include <stdlib.h>
#include <string.h>

#define MAX_CANDIDATES 5
#define VOTER_COUNT 10

int votes[MAX_CANDIDATES] = {0};
pthread_mutex_t vote_mutex;

void *cast_vote(void *candidate_num) {
    int num = *(int *)candidate_num;
    
    // Lock the mutex before modifying the shared resource
    pthread_mutex_lock(&vote_mutex);
    
    votes[num]++;
    
    printf("Vote cast for candidate %d. Total votes: %d\n", num + 1, votes[num]);
    
    // Unlock the mutex after the modification
    pthread_mutex_unlock(&vote_mutex);
    
    return NULL;
}

int main() {
    pthread_t voters[VOTER_COUNT];
    int candidate_numbers[VOTER_COUNT];
    
    // Initialize mutex
    if (pthread_mutex_init(&vote_mutex, NULL) != 0) {
        printf("Mutex initialization failed\n");
        return 1;
    }

    printf("Welcome to the Electronic Voting System!\n");
    
    for (int i = 0; i < VOTER_COUNT; i++) {
        candidate_numbers[i] = rand() % MAX_CANDIDATES; // Random candidate selection
        if (pthread_create(&voters[i], NULL, cast_vote, (void *)&candidate_numbers[i]) != 0) {
            printf("Error creating thread for voter %d\n", i);
            return 1;
        }
    }

    for (int i = 0; i < VOTER_COUNT; i++) {
        pthread_join(voters[i], NULL); // Wait for all threads to finish
    }

    // Print final vote counts
    printf("\nFinal vote counts:\n");
    for (int i = 0; i < MAX_CANDIDATES; i++) {
        printf("Candidate %d: %d votes\n", i + 1, votes[i]);
    }

    // Destroy mutex
    pthread_mutex_destroy(&vote_mutex);

    return 0;
}