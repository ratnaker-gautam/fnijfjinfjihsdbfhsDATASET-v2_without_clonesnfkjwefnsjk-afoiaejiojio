//Falcon-180B DATASET v1.0 Category: Electronic Voting System ; Style: satisfied
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_CANDIDATES 10
#define MAX_VOTERS 100
#define MAX_NAME_LENGTH 50

typedef struct {
    char name[MAX_NAME_LENGTH];
    int votes;
} Candidate;

typedef struct {
    char name[MAX_NAME_LENGTH];
    int voterID;
} Voter;

Candidate candidates[MAX_CANDIDATES];
Voter voters[MAX_VOTERS];
int numCandidates = 0;
int numVoters = 0;
int totalVotes = 0;

void addCandidate(char name[MAX_NAME_LENGTH]) {
    if (numCandidates >= MAX_CANDIDATES) {
        printf("Error: Maximum number of candidates reached.\n");
        return;
    }
    strcpy(candidates[numCandidates].name, name);
    candidates[numCandidates].votes = 0;
    numCandidates++;
}

void addVoter(char name[MAX_NAME_LENGTH], int voterID) {
    if (numVoters >= MAX_VOTERS) {
        printf("Error: Maximum number of voters reached.\n");
        return;
    }
    strcpy(voters[numVoters].name, name);
    voters[numVoters].voterID = voterID;
    numVoters++;
}

void vote(int voterID, int candidateIndex) {
    if (candidateIndex < 0 || candidateIndex >= numCandidates) {
        printf("Error: Invalid candidate.\n");
        return;
    }
    if (voterID < 1 || voterID > numVoters) {
        printf("Error: Invalid voter.\n");
        return;
    }
    candidates[candidateIndex].votes++;
    totalVotes++;
}

void printResults() {
    printf("Election Results:\n");
    printf("-----------------\n");
    for (int i = 0; i < numCandidates; i++) {
        printf("%s: %d votes\n", candidates[i].name, candidates[i].votes);
    }
}

int main() {
    addCandidate("Candidate 1");
    addCandidate("Candidate 2");
    addCandidate("Candidate 3");
    addVoter("John Doe", 1);
    addVoter("Jane Doe", 2);
    vote(1, 0);
    vote(2, 1);
    vote(3, 2);
    printResults();
    return 0;
}