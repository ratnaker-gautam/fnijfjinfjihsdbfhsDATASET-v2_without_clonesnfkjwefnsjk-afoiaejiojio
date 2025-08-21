//Gemma-7B DATASET v1.0 Category: Electronic Voting System ; Style: ephemeral
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_CANDIDATES 5

typedef struct Candidate {
    char name[20];
    int votes;
} Candidate;

Candidate candidates[MAX_CANDIDATES];

void initCandidates() {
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

    printf("Error: Maximum number of candidates reached.\n");
}

void vote(char *candidate) {
    for (int i = 0; i < MAX_CANDIDATES; i++) {
        if (strcmp(candidates[i].name, candidate) == 0) {
            candidates[i].votes++;
            return;
        }
    }

    printf("Error: Candidate not found.\n");
}

int main() {
    initCandidates();

    addCandidate("John Doe");
    addCandidate("Jane Doe");
    addCandidate("Bill Smith");

    vote("John Doe");
    vote("Jane Doe");
    vote("Bill Smith");

    printResults();

    return 0;
}

void printResults() {
    printf("Results:\n");
    for (int i = 0; i < MAX_CANDIDATES; i++) {
        printf("%s: %d votes\n", candidates[i].name, candidates[i].votes);
    }

    printf("Winner: %s\n", candidates[0].name);
}