//Falcon-180B DATASET v1.0 Category: Electronic Voting System ; Style: peaceful
#include <stdio.h>
#include <stdlib.h>

#define MAX_CANDIDATES 5
#define MAX_VOTERS 100
#define VOTE_SUCCESS 0
#define VOTE_FAILURE 1

typedef struct {
    char name[50];
    int votes;
} candidate;

typedef struct {
    int voterID;
    int voted;
} voter;

candidate candidates[MAX_CANDIDATES];
voter voters[MAX_VOTERS];
int numCandidates = 0;
int numVoters = 0;

// Function to add a candidate
void addCandidate(char name[50]) {
    if (numCandidates >= MAX_CANDIDATES) {
        printf("Error: Maximum number of candidates reached.\n");
        return;
    }
    strcpy(candidates[numCandidates].name, name);
    candidates[numCandidates].votes = 0;
    numCandidates++;
}

// Function to add a voter
void addVoter(int voterID) {
    if (numVoters >= MAX_VOTERS) {
        printf("Error: Maximum number of voters reached.\n");
        return;
    }
    voters[numVoters].voterID = voterID;
    voters[numVoters].voted = 0;
    numVoters++;
}

// Function to cast a vote
int castVote(int voterID, int candidateIndex) {
    int i;
    for (i = 0; i < numVoters; i++) {
        if (voters[i].voterID == voterID &&!voters[i].voted) {
            voters[i].voted = 1;
            candidates[candidateIndex].votes++;
            return VOTE_SUCCESS;
        }
    }
    return VOTE_FAILURE;
}

// Function to display the results
void displayResults() {
    int i;
    printf("\nResults:\n");
    for (i = 0; i < numCandidates; i++) {
        printf("%s: %d votes\n", candidates[i].name, candidates[i].votes);
    }
}

int main() {
    int choice, candidateIndex;
    char name[50];

    // Initialize the system
    numCandidates = 0;
    numVoters = 0;

    // Add candidates
    addCandidate("Candidate 1");
    addCandidate("Candidate 2");
    addCandidate("Candidate 3");

    // Add voters
    addVoter(1);
    addVoter(2);
    addVoter(3);

    // Cast votes
    castVote(1, 0);
    castVote(2, 1);
    castVote(3, 2);

    // Display results
    displayResults();

    return 0;
}