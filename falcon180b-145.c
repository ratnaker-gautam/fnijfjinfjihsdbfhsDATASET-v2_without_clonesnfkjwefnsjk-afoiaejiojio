//Falcon-180B DATASET v1.0 Category: Electronic Voting System ; Style: statistical
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define MAX_CANDIDATES 10
#define MAX_VOTERS 1000

typedef struct {
    char name[50];
    int votes;
} Candidate;

typedef struct {
    int voterID;
    int voted;
} Voter;

Candidate candidates[MAX_CANDIDATES];
Voter voters[MAX_VOTERS];

void initCandidates() {
    int i;
    for (i = 0; i < MAX_CANDIDATES; i++) {
        candidates[i].votes = 0;
    }
}

void initVoters() {
    int i;
    for (i = 0; i < MAX_VOTERS; i++) {
        voters[i].voted = 0;
    }
}

void addCandidate(char* name) {
    int i;
    for (i = 0; i < MAX_CANDIDATES; i++) {
        if (candidates[i].votes == 0) {
            strcpy(candidates[i].name, name);
            break;
        }
    }
}

void vote(int voterID, int candidateID) {
    int i;
    for (i = 0; i < MAX_CANDIDATES; i++) {
        if (strcmp(candidates[i].name, "")!= 0) {
            if (candidateID == i) {
                candidates[i].votes++;
                voters[voterID].voted = 1;
                break;
            }
        }
    }
}

void printResults() {
    int i;
    for (i = 0; i < MAX_CANDIDATES; i++) {
        if (strcmp(candidates[i].name, "")!= 0) {
            printf("%s: %d votes\n", candidates[i].name, candidates[i].votes);
        }
    }
}

int main() {
    srand(time(NULL));
    initCandidates();
    initVoters();

    addCandidate("John Doe");
    addCandidate("Jane Smith");

    int numVoters = rand() % MAX_VOTERS + 1;

    int i;
    for (i = 0; i < numVoters; i++) {
        int candidateID = rand() % MAX_CANDIDATES;
        vote(i, candidateID);
    }

    printResults();

    return 0;
}