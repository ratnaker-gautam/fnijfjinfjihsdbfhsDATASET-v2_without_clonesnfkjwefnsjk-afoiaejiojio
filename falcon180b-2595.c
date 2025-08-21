//Falcon-180B DATASET v1.0 Category: Electronic Voting System ; Style: lively
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>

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

void addVoter(char* name, int voterID) {
    if (numVoters >= MAX_VOTERS) {
        printf("Error: Maximum number of voters reached.\n");
        return;
    }

    strcpy(voters[numVoters].name, name);
    voters[numVoters].voterID = voterID;
    voters[numVoters].voted = 0;

    numVoters++;
}

void vote(int voterID, int candidateID) {
    int i;

    for (i = 0; i < numVoters; i++) {
        if (voters[i].voterID == voterID &&!voters[i].voted) {
            voters[i].voted = 1;

            int j;
            for (j = 0; j < numCandidates; j++) {
                if (candidates[j].name[0] == candidateID + 'A') {
                    candidates[j].votes++;
                    break;
                }
            }

            break;
        }
    }
}

void printResults() {
    int i;

    printf("Election Results:\n");
    for (i = 0; i < numCandidates; i++) {
        printf("%s: %d votes\n", candidates[i].name, candidates[i].votes);
    }
}

int main() {
    int i, j;

    printf("Welcome to the Electronic Voting System!\n");

    addCandidate("Alice");
    addCandidate("Bob");
    addCandidate("Charlie");

    addVoter("John", 1);
    addVoter("Jane", 2);
    addVoter("Jim", 3);

    vote(1, 1);
    vote(2, 2);
    vote(3, 3);

    printResults();

    return 0;
}