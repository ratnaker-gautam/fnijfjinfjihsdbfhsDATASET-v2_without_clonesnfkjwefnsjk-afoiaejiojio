//Falcon-180B DATASET v1.0 Category: Electronic Voting System ; Style: paranoid
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <stdbool.h>

#define MAX_CANDIDATES 10
#define MAX_VOTERS 1000
#define MAX_VOTER_NAME_LENGTH 50
#define MAX_CANDIDATE_NAME_LENGTH 50

typedef struct {
    char name[MAX_CANDIDATE_NAME_LENGTH];
    int votes;
} Candidate;

typedef struct {
    char name[MAX_VOTER_NAME_LENGTH];
    int voterID;
    bool voted;
} Voter;

Candidate candidates[MAX_CANDIDATES];
Voter voters[MAX_VOTERS];
int numCandidates = 0;
int numVoters = 0;

void initialize() {
    for (int i = 0; i < MAX_CANDIDATES; i++) {
        candidates[i].votes = 0;
    }
    for (int i = 0; i < MAX_VOTERS; i++) {
        voters[i].voted = false;
    }
    numCandidates = 0;
    numVoters = 0;
}

void addCandidate(char* name) {
    if (numCandidates >= MAX_CANDIDATES) {
        printf("Error: Too many candidates.\n");
        return;
    }
    strncpy(candidates[numCandidates].name, name, MAX_CANDIDATE_NAME_LENGTH);
    numCandidates++;
}

void addVoter(char* name, int voterID) {
    if (numVoters >= MAX_VOTERS) {
        printf("Error: Too many voters.\n");
        return;
    }
    strncpy(voters[numVoters].name, name, MAX_VOTER_NAME_LENGTH);
    voters[numVoters].voterID = voterID;
    numVoters++;
}

void vote(int candidateIndex, int voterID) {
    if (candidateIndex < 0 || candidateIndex >= numCandidates) {
        printf("Error: Invalid candidate.\n");
        return;
    }
    if (voterID < 0 || voterID >= numVoters) {
        printf("Error: Invalid voter.\n");
        return;
    }
    if (voters[voterID].voted) {
        printf("Error: Voter has already voted.\n");
        return;
    }
    candidates[candidateIndex].votes++;
    voters[voterID].voted = true;
}

void printResults() {
    printf("Votes:\n");
    for (int i = 0; i < numCandidates; i++) {
        printf("%s: %d\n", candidates[i].name, candidates[i].votes);
    }
}

int main() {
    initialize();

    addCandidate("Alice");
    addCandidate("Bob");
    addCandidate("Charlie");

    addVoter("Dave", 1);
    addVoter("Eve", 2);
    addVoter("Frank", 3);

    vote(0, 1);
    vote(1, 2);
    vote(2, 3);

    printResults();

    return 0;
}