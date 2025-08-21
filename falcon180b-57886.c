//Falcon-180B DATASET v1.0 Category: Electronic Voting System ; Style: irregular
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_CANDIDATES 10
#define MAX_VOTERS 100
#define MAX_VOTER_NAME_LENGTH 50
#define MAX_CANDIDATE_NAME_LENGTH 50

typedef struct {
    char name[MAX_CANDIDATE_NAME_LENGTH];
    int votes;
} Candidate;

typedef struct {
    char name[MAX_VOTER_NAME_LENGTH];
    int voterID;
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

void addVoter(char* name) {
    if (numVoters >= MAX_VOTERS) {
        printf("Error: Maximum number of voters reached.\n");
        return;
    }
    strcpy(voters[numVoters].name, name);
    voters[numVoters].voterID = numVoters + 1;
    numVoters++;
}

void vote(int voterID, int candidateIndex) {
    for (int i = 0; i < numCandidates; i++) {
        if (candidates[i].votes == 0 && strcmp(candidates[i].name, candidates[candidateIndex].name) == 0) {
            candidates[i].votes++;
            candidates[candidateIndex].votes--;
            break;
        }
    }
    for (int i = 0; i < numVoters; i++) {
        if (voters[i].voterID == voterID) {
            voters[i].voterID = -1;
            break;
        }
    }
}

void printResults() {
    printf("\nElection Results:\n");
    for (int i = 0; i < numCandidates; i++) {
        printf("%s - %d votes\n", candidates[i].name, candidates[i].votes);
    }
}

int main() {
    addCandidate("John Doe");
    addCandidate("Jane Doe");
    addVoter("Alice");
    addVoter("Bob");
    addVoter("Charlie");

    vote(1, 0);
    vote(2, 1);
    vote(3, 0);

    printResults();

    return 0;
}