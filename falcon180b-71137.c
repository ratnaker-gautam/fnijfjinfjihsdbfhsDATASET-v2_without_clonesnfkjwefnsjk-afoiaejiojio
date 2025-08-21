//Falcon-180B DATASET v1.0 Category: Electronic Voting System ; Style: funny
#include <stdio.h>
#include <stdlib.h>
#include <stdbool.h>
#include <string.h>

#define MAX_CANDIDATES 10
#define MAX_VOTERS 1000
#define MAX_VOTE_OPTIONS 4
#define VOTE_OPTIONS_PER_CANDIDATE 3

typedef struct {
    char name[50];
    int votes;
} Candidate;

typedef struct {
    char name[50];
    int voteOption;
} Voter;

Candidate candidates[MAX_CANDIDATES];
Voter voters[MAX_VOTERS];
int numCandidates;
int numVoters;

void init() {
    numCandidates = 0;
    numVoters = 0;
}

void addCandidate(char* name) {
    if(numCandidates >= MAX_CANDIDATES) {
        printf("Sorry, we can't add more than %d candidates.\n", MAX_CANDIDATES);
        return;
    }

    strcpy(candidates[numCandidates].name, name);
    candidates[numCandidates].votes = 0;
    numCandidates++;
}

void addVoter(char* name) {
    if(numVoters >= MAX_VOTERS) {
        printf("Sorry, we can't add more than %d voters.\n", MAX_VOTERS);
        return;
    }

    strcpy(voters[numVoters].name, name);
    numVoters++;
}

void vote(int voterID, int candidateID, int voteOption) {
    if(voterID >= numVoters || candidateID >= numCandidates || voteOption >= MAX_VOTE_OPTIONS) {
        printf("Invalid input.\n");
        return;
    }

    candidates[candidateID].votes++;
    voters[voterID].voteOption = voteOption;
}

void printResults() {
    printf("Election Results:\n");
    for(int i=0; i<numCandidates; i++) {
        printf("%s: %d votes\n", candidates[i].name, candidates[i].votes);
    }
}

int main() {
    init();

    addCandidate("John Doe");
    addCandidate("Jane Smith");
    addCandidate("Bob Johnson");

    addVoter("Alice");
    addVoter("Bob");
    addVoter("Charlie");

    vote(0, 0, 1);
    vote(1, 1, 2);
    vote(2, 0, 2);

    printResults();

    return 0;
}