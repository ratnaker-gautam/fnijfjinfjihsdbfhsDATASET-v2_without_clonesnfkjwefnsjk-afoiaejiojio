//Gemma-7B DATASET v1.0 Category: Electronic Voting System ; Style: configurable
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_CANDIDATES 10
#define MAX_VOTES 100

typedef struct Voter {
    char name[20];
    int vote;
} Voter;

typedef struct Candidate {
    char name[20];
    int votes;
} Candidate;

void vote(Voter *voter, Candidate *candidates) {
    int i;
    for (i = 0; i < MAX_CANDIDATES; i++) {
        if (strcmp(voter->name, candidates[i].name) == 0) {
            candidates[i].votes++;
            voter->vote = 1;
            break;
        }
    }

    if (voter->vote == 0) {
        printf("Error: invalid vote.\n");
    }
}

void displayResults(Candidate *candidates) {
    int i;
    for (i = 0; i < MAX_CANDIDATES; i++) {
        printf("%s: %d votes\n", candidates[i].name, candidates[i].votes);
    }
}

int main() {
    Voter voters[MAX_VOTES];
    Candidate candidates[MAX_CANDIDATES];

    // Initialize voters and candidates
    for (int i = 0; i < MAX_VOTES; i++) {
        voters[i].vote = 0;
    }

    for (int i = 0; i < MAX_CANDIDATES; i++) {
        candidates[i].votes = 0;
    }

    // Voting loop
    for (int i = 0; i < MAX_VOTES; i++) {
        printf("Enter your name: ");
        scanf("%s", voters[i].name);

        printf("Enter your vote: ");
        scanf("%d", &voters[i].vote);

        vote(&voters[i], candidates);
    }

    // Display results
    displayResults(candidates);

    return 0;
}