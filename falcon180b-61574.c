//Falcon-180B DATASET v1.0 Category: Electronic Voting System ; Style: expert-level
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
} Voter;

Candidate candidates[MAX_CANDIDATES];
Voter voters[MAX_VOTERS];
int numCandidates = 0;
int numVoters = 0;

void addCandidate(char* name) {
    if (numCandidates >= MAX_CANDIDATES) {
        printf("Cannot add more candidates. Maximum limit reached.\n");
        return;
    }
    strcpy(candidates[numCandidates].name, name);
    candidates[numCandidates].votes = 0;
    numCandidates++;
}

void addVoter(char* name, int voterID) {
    if (numVoters >= MAX_VOTERS) {
        printf("Cannot add more voters. Maximum limit reached.\n");
        return;
    }
    strcpy(voters[numVoters].name, name);
    voters[numVoters].voterID = voterID;
    numVoters++;
}

void castVote(int voterID, int candidateIndex) {
    if (voterID < 1 || voterID > numVoters) {
        printf("Invalid voter ID.\n");
        return;
    }
    if (candidateIndex < 1 || candidateIndex > numCandidates) {
        printf("Invalid candidate index.\n");
        return;
    }
    candidates[candidateIndex - 1].votes++;
}

void printCandidates() {
    printf("Candidates:\n");
    for (int i = 0; i < numCandidates; i++) {
        printf("%s - %d votes\n", candidates[i].name, candidates[i].votes);
    }
}

void printVotes() {
    printf("Votes:\n");
    for (int i = 0; i < numCandidates; i++) {
        printf("%s - %d votes\n", candidates[i].name, candidates[i].votes);
    }
}

int main() {
    addCandidate("John Doe");
    addCandidate("Jane Doe");
    addVoter("Alice", 1);
    addVoter("Bob", 2);
    castVote(1, 1);
    castVote(2, 2);
    printCandidates();
    printVotes();
    return 0;
}