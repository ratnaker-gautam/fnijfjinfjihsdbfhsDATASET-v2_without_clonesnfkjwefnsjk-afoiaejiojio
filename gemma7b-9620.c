//Gemma-7B DATASET v1.0 Category: Electronic Voting System ; Style: visionary
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_CANDIDATES 10
#define MAX_VOTES 100

typedef struct Candidate {
    char name[20];
    int votes;
} Candidate;

Candidate candidates[MAX_CANDIDATES];

void initializeCandidates() {
    for (int i = 0; i < MAX_CANDIDATES; i++) {
        candidates[i].name[0] = '\0';
        candidates[i].votes = 0;
    }
}

void addVote(char candidateName) {
    for (int i = 0; i < MAX_CANDIDATES; i++) {
        if (strcmp(candidates[i].name, candidateName) == 0) {
            candidates[i].votes++;
            return;
        }
    }

    // Candidate not found, add new candidate
    Candidate newCandidate;
    strcpy(newCandidate.name, candidateName);
    newCandidate.votes = 1;
    candidates[MAX_CANDIDATES - 1] = newCandidate;
}

int main() {
    initializeCandidates();

    // Voting process
    addVote("John Doe");
    addVote("Jane Doe");
    addVote("Bill Smith");
    addVote("John Doe");
    addVote("Alice White");

    // Print results
    for (int i = 0; i < MAX_CANDIDATES; i++) {
        printf("%s has received %d votes.\n", candidates[i].name, candidates[i].votes);
    }

    return 0;
}