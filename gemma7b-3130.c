//Gemma-7B DATASET v1.0 Category: Electronic Voting System ; Style: immersive
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <time.h>

#define MAX_CANDIDATES 5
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

void addVote(char candidate) {
    for (int i = 0; i < MAX_CANDIDATES; i++) {
        if (strcmp(candidates[i].name, candidate) == 0) {
            candidates[i].votes++;
            return;
        }
    }

    printf("Error: Candidate not found.\n");
}

void displayResults() {
    printf("Election Results:\n");
    for (int i = 0; i < MAX_CANDIDATES; i++) {
        if (candidates[i].name[0] != '\0') {
            printf("%s: %d votes\n", candidates[i].name, candidates[i].votes);
        }
    }

    int winner = -1;
    for (int i = 0; i < MAX_CANDIDATES; i++) {
        if (candidates[i].votes > winner) {
            winner = i;
        }
    }

    if (winner != -1) {
        printf("Winner: %s\n", candidates[winner].name);
    } else {
        printf("No winner.\n");
    }
}

int main() {
    initializeCandidates();

    // Add votes
    addVote("John Doe");
    addVote("Jane Doe");
    addVote("Bill Smith");
    addVote("Mary Johnson");
    addVote("John Doe");

    // Display results
    displayResults();

    return 0;
}