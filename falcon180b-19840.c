//Falcon-180B DATASET v1.0 Category: Electronic Voting System ; Style: active
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_CANDIDATES 10
#define MAX_VOTERS 1000
#define MAX_NAME_LENGTH 100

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

void addCandidate(char* name) {
    if (numCandidates >= MAX_CANDIDATES) {
        printf("Error: Maximum number of candidates reached.\n");
        return;
    }
    strcpy(candidates[numCandidates].name, name);
    candidates[numCandidates].votes = 0;
    numCandidates++;
}

void addVoter(char* name, int voterID) {
    if (numVoters >= MAX_VOTERS) {
        printf("Error: Maximum number of voters reached.\n");
        return;
    }
    strcpy(voters[numVoters].name, name);
    voters[numVoters].voterID = voterID;
    numVoters++;
}

void vote(int voterID, int candidateID) {
    for (int i = 0; i < numVoters; i++) {
        if (voters[i].voterID == voterID) {
            for (int j = 0; j < numCandidates; j++) {
                if (candidates[j].votes == candidateID) {
                    candidates[j].votes++;
                    break;
                }
            }
            break;
        }
    }
}

void displayCandidates() {
    printf("Candidate Name | Votes\n");
    for (int i = 0; i < numCandidates; i++) {
        printf("%s | %d\n", candidates[i].name, candidates[i].votes);
    }
}

void displayResults() {
    printf("\nResults:\n");
    for (int i = 0; i < numCandidates; i++) {
        printf("%s: %d votes\n", candidates[i].name, candidates[i].votes);
    }
}

int main() {
    addCandidate("Candidate A");
    addCandidate("Candidate B");
    addCandidate("Candidate C");

    addVoter("Voter A", 1);
    addVoter("Voter B", 2);
    addVoter("Voter C", 3);

    vote(1, 0);
    vote(2, 1);
    vote(3, 1);

    displayCandidates();

    return 0;
}