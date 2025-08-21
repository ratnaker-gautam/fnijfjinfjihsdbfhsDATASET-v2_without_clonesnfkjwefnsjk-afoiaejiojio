//GPT-4o-mini DATASET v1.0 Category: Electronic Voting System ; Style: asynchronous
#include <stdio.h>
#include <stdlib.h>
#include <pthread.h>
#include <string.h>
#include <unistd.h>

#define MAX_VOTERS 100
#define NUM_CANDIDATES 3

// Structure to hold voting data
typedef struct {
    int votes[NUM_CANDIDATES];
    int totalVotes;
    pthread_mutex_t lock;
} VotingData;

VotingData votingData;

// Function prototypes
void* castVote(void* voterID);
void* countVotes(void* arg);
void displayResults();

int main() {
    pthread_t voters[MAX_VOTERS];
    pthread_t counter;
    int voterIDs[MAX_VOTERS];

    // Initialize the voting data
    memset(votingData.votes, 0, sizeof(votingData.votes));
    votingData.totalVotes = 0;
    pthread_mutex_init(&votingData.lock, NULL);

    // Create threads for voters
    for(int i = 0; i < MAX_VOTERS; i++) {
        voterIDs[i] = i + 1; // Assign unique voter IDs
        if(pthread_create(&voters[i], NULL, castVote, (void*)&voterIDs[i]) != 0) {
            perror("Failed to create voter thread");
            exit(EXIT_FAILURE);
        }
        sleep(1); // Simulate time between voter threads starting
    }

    // Create thread for counting votes
    if(pthread_create(&counter, NULL, countVotes, NULL) != 0) {
        perror("Failed to create counter thread");
        exit(EXIT_FAILURE);
    }

    // Wait for all voter threads to finish
    for(int i = 0; i < MAX_VOTERS; i++) {
        pthread_join(voters[i], NULL);
    }

    // Wait for counter thread to finish
    pthread_join(counter, NULL);

    // Destroy the mutex
    pthread_mutex_destroy(&votingData.lock);

    return 0;
}

void* castVote(void* voterID) {
    int id = *((int*)voterID);
    int candidateVote = rand() % NUM_CANDIDATES; // Randomly select a candidate
    printf("Voter %d casts vote for candidate %d\n", id, candidateVote + 1);

    // Lock the voting data, cast the vote, and unlock
    pthread_mutex_lock(&votingData.lock);
    votingData.votes[candidateVote]++;
    votingData.totalVotes++;
    pthread_mutex_unlock(&votingData.lock);

    return NULL;
}

void* countVotes(void* arg) {
    sleep(5); // Simulate time delay for vote casting

    // Display results
    displayResults();
    return NULL;
}

void displayResults() {
    printf("Voting Results:\n");
    printf("Total Votes: %d\n", votingData.totalVotes);
    for(int i = 0; i < NUM_CANDIDATES; i++) {
        printf("Candidate %d: %d votes (%.2f%%)\n", i + 1, 
               votingData.votes[i], 
               (votingData.totalVotes > 0) ? (votingData.votes[i] * 100.0 / votingData.totalVotes) : 0);
    }
}