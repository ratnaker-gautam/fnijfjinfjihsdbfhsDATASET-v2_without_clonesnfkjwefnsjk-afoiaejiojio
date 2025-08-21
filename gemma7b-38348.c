//Gemma-7B DATASET v1.0 Category: Electronic Voting System ; Style: dynamic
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

void addCandidate(char *name) {
    for (int i = 0; i < MAX_CANDIDATES; i++) {
        if (candidates[i].name[0] == '\0') {
            strcpy(candidates[i].name, name);
            return;
        }
    }

    printf("Error: maximum number of candidates reached.\n");
}

void vote(char *candidate) {
    for (int i = 0; i < MAX_CANDIDATES; i++) {
        if (strcmp(candidates[i].name, candidate) == 0) {
            candidates[i].votes++;
            return;
        }
    }

    printf("Error: invalid candidate name.\n");
}

void printResults() {
    for (int i = 0; i < MAX_CANDIDATES; i++) {
        printf("%s: %d votes\n", candidates[i].name, candidates[i].votes);
    }

    int winner = 0;
    for (int i = 0; i < MAX_CANDIDATES; i++) {
        if (candidates[i].votes > winner) {
            winner = i;
        }
    }

    printf("Winner: %s\n", candidates[winner].name);
}

int main() {
    initializeCandidates();

    // Add candidates
    addCandidate("John Doe");
    addCandidate("Jane Doe");
    addCandidate("Bill Smith");

    // Vote
    vote("John Doe");
    vote("Jane Doe");
    vote("Bill Smith");
    vote("Invalid Candidate");

    // Print results
    printResults();

    return 0;
}