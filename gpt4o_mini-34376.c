//GPT-4o-mini DATASET v1.0 Category: Electronic Voting System ; Style: multi-threaded
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <pthread.h>
#include <unistd.h>

#define MAX_CANDIDATES 5
#define MAX_VOTERS 100

typedef struct {
    char name[50];
    int votes;
} Candidate;

typedef struct {
    Candidate candidates[MAX_CANDIDATES];
    int totalVotes;
    pthread_mutex_t lock;
} VotingSystem;

VotingSystem votingSystem = { .totalVotes = 0, .lock = PTHREAD_MUTEX_INITIALIZER };
int isVotingOpen = 1;

void* voter(void* arg) {
    int voterId = *((int*)arg);

    while (isVotingOpen) {
        int candidateIndex = rand() % MAX_CANDIDATES;

        pthread_mutex_lock(&votingSystem.lock);
        
        // Check if voting is still open
        if (!isVotingOpen) {
            pthread_mutex_unlock(&votingSystem.lock);
            break;
        }

        votingSystem.candidates[candidateIndex].votes++;
        votingSystem.totalVotes++;
        printf("Voter %d voted for %s. Total votes: %d\n",
            voterId, votingSystem.candidates[candidateIndex].name, votingSystem.candidates[candidateIndex].votes);

        pthread_mutex_unlock(&votingSystem.lock);

        // Simulate time between votes
        sleep(rand() % 3);
    }

    return NULL;
}

void* endVoting(void* arg) {
    sleep(10); // Voting lasts for 10 seconds

    pthread_mutex_lock(&votingSystem.lock);
    isVotingOpen = 0;
    printf("Voting has ended.\n");
    pthread_mutex_unlock(&votingSystem.lock);

    return NULL;
}

void displayResults() {
    pthread_mutex_lock(&votingSystem.lock);
    printf("\n--- Voting Results ---\n");
    for (int i = 0; i < MAX_CANDIDATES; i++) {
        printf("%s: %d votes\n", votingSystem.candidates[i].name, votingSystem.candidates[i].votes);
    }
    printf("Total Votes: %d\n", votingSystem.totalVotes);
    pthread_mutex_unlock(&votingSystem.lock);
}

int main() {
    srand(time(NULL));

    // Initialize candidates
    strcpy(votingSystem.candidates[0].name, "Alice");
    strcpy(votingSystem.candidates[1].name, "Bob");
    strcpy(votingSystem.candidates[2].name, "Charlie");
    strcpy(votingSystem.candidates[3].name, "Diana");
    strcpy(votingSystem.candidates[4].name, "Edward");

    pthread_t voterThreads[MAX_VOTERS];
    pthread_t endVotingThread;

    // Create voter threads
    int voterIds[MAX_VOTERS];
    for (int i = 0; i < MAX_VOTERS; i++) {
        voterIds[i] = i + 1;
        pthread_create(&voterThreads[i], NULL, voter, &voterIds[i]);
    }

    // Create a thread to end voting
    pthread_create(&endVotingThread, NULL, endVoting, NULL);

    // Wait for voter threads to finish
    for (int i = 0; i < MAX_VOTERS; i++) {
        pthread_join(voterThreads[i], NULL);
    }

    // Wait for the end voting thread to finish
    pthread_join(endVotingThread, NULL);

    // Display results
    displayResults();

    return 0;
}