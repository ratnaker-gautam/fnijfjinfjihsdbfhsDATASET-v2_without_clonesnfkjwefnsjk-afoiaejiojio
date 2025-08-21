//Falcon-180B DATASET v1.0 Category: Electronic Voting System ; Style: innovative
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_CANDIDATES 10
#define MAX_VOTERS 1000
#define MAX_NAME_LENGTH 50

typedef struct {
    char name[MAX_NAME_LENGTH];
    int votes;
} Candidate;

typedef struct {
    int voterID;
    int voted;
} Voter;

Candidate candidates[MAX_CANDIDATES];
Voter voters[MAX_VOTERS];

int numCandidates = 0;
int numVoters = 0;

void addCandidate(char* name) {
    if (numCandidates >= MAX_CANDIDATES) {
        printf("Error: Maximum number of candidates reached.\n");
        return;
    }

    strcpy(candidates[numCandidates].name, name);
    candidates[numCandidates].votes = 0;
    numCandidates++;
}

void addVoter(int voterID) {
    if (numVoters >= MAX_VOTERS) {
        printf("Error: Maximum number of voters reached.\n");
        return;
    }

    voters[numVoters].voterID = voterID;
    voters[numVoters].voted = 0;
    numVoters++;
}

void vote(int voterID, int candidateIndex) {
    if (voterID < 1 || voterID > numVoters) {
        printf("Error: Invalid voter ID.\n");
        return;
    }

    if (candidateIndex < 1 || candidateIndex > numCandidates) {
        printf("Error: Invalid candidate index.\n");
        return;
    }

    if (voters[voterID - 1].voted) {
        printf("Error: Voter has already voted.\n");
        return;
    }

    candidates[candidateIndex - 1].votes++;
    voters[voterID - 1].voted = 1;
}

void displayResults() {
    printf("Election Results:\n");
    printf("-----------------\n");

    for (int i = 0; i < numCandidates; i++) {
        printf("%s: %d votes\n", candidates[i].name, candidates[i].votes);
    }
}

int main() {
    // Add candidates
    addCandidate("John Doe");
    addCandidate("Jane Smith");
    addCandidate("Bob Johnson");

    // Add voters
    addVoter(1);
    addVoter(2);
    addVoter(3);

    // Cast votes
    vote(1, 1);
    vote(2, 2);
    vote(3, 1);

    // Display results
    displayResults();

    return 0;
}