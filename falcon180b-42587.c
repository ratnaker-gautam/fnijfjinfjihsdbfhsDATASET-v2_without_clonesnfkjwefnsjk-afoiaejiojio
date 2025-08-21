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
} candidate;

typedef struct {
    char name[MAX_NAME_LENGTH];
    int voterID;
    int voted;
} voter;

candidate candidates[MAX_CANDIDATES];
voter voters[MAX_VOTERS];
int numCandidates = 0;
int numVoters = 0;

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

void vote(int candidateIndex, int voterID) {
    if (candidateIndex >= 0 && candidateIndex < numCandidates) {
        if (voters[voterID].voted) {
            printf("You have already voted!\n");
        } else {
            candidates[candidateIndex].votes++;
            voters[voterID].voted = 1;
            printf("Your vote has been counted.\n");
        }
    } else {
        printf("Invalid candidate index.\n");
    }
}

void viewResults() {
    printf("Election Results:\n");
    for (int i = 0; i < numCandidates; i++) {
        printf("%s: %d votes\n", candidates[i].name, candidates[i].votes);
    }
}

int main() {
    addCandidate("John");
    addCandidate("Jane");
    addCandidate("Bob");

    addVoter("Alice", 1);
    addVoter("Bob", 2);
    addVoter("Charlie", 3);

    vote(0, 1);
    vote(1, 2);
    vote(2, 3);

    viewResults();

    return 0;
}