//Falcon-180B DATASET v1.0 Category: Electronic Voting System ; Style: relaxed
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define MAX_CANDIDATES 10
#define MAX_VOTERS 100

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

void addCandidate(char name[50]) {
    int i;
    for (i = 0; i < MAX_CANDIDATES; i++) {
        if (candidates[i].votes == 0) {
            strcpy(candidates[i].name, name);
            break;
        }
    }
}

void addVoter(int voterID) {
    int i;
    for (i = 0; i < MAX_VOTERS; i++) {
        if (voters[i].voterID == 0) {
            voters[i].voterID = voterID;
            break;
        }
    }
}

void vote(int voterID, int candidateID) {
    int i;
    for (i = 0; i < MAX_VOTERS; i++) {
        if (voters[i].voterID == voterID &&!voters[i].voted) {
            candidates[candidateID - 1].votes++;
            voters[i].voted = 1;
            break;
        }
    }
}

void printResults() {
    int i;
    for (i = 0; i < MAX_CANDIDATES; i++) {
        if (candidates[i].votes > 0) {
            printf("%s: %d votes\n", candidates[i].name, candidates[i].votes);
        }
    }
}

int main() {
    int i;
    srand(time(NULL));

    initCandidates();
    initVoters();

    addCandidate("Candidate 1");
    addCandidate("Candidate 2");
    addCandidate("Candidate 3");

    addVoter(1);
    addVoter(2);
    addVoter(3);

    vote(1, 1);
    vote(2, 2);
    vote(3, 3);

    printResults();

    return 0;
}