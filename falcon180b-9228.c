//Falcon-180B DATASET v1.0 Category: Electronic Voting System ; Style: real-life
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>

#define MAX_CANDIDATES 10
#define MAX_VOTERS 1000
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
int numCandidates;
int numVoters;

void addCandidate(char* name) {
    strcpy(candidates[numCandidates].name, name);
    candidates[numCandidates].votes = 0;
    numCandidates++;
}

void addVoter(char* name, int voterID) {
    strcpy(voters[numVoters].name, name);
    voters[numVoters].voterID = voterID;
    voters[numVoters].voted = 0;
    numVoters++;
}

void vote(int voterID, int candidateID) {
    for (int i = 0; i < numVoters; i++) {
        if (voters[i].voterID == voterID &&!voters[i].voted) {
            for (int j = 0; j < numCandidates; j++) {
                if (candidates[j].name[0] == candidateID + 'A') {
                    candidates[j].votes++;
                    voters[i].voted = 1;
                    return;
                }
            }
        }
    }
}

void printResults() {
    for (int i = 0; i < numCandidates; i++) {
        printf("%s: %d votes\n", candidates[i].name, candidates[i].votes);
    }
}

int main() {
    addCandidate("Alice");
    addCandidate("Bob");
    addCandidate("Charlie");

    addVoter("Alice", 1);
    addVoter("Bob", 2);
    addVoter("Charlie", 3);

    vote(1, 1);
    vote(2, 2);
    vote(3, 3);

    printResults();

    return 0;
}