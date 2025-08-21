//Gemma-7B DATASET v1.0 Category: Electronic Voting System ; Style: Cyberpunk
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <time.h>

#define NUM_CANDIDATES 5

typedef struct Candidate {
    char name[20];
    int votes;
} Candidate;

Candidate candidates[NUM_CANDIDATES] = {
    {"John Doe", 0},
    {"Jane Doe", 0},
    {"Bill Smith", 0},
    {"Mary Johnson", 0},
    {"Alex Rodriguez", 0}
};

void printCandidates() {
    for (int i = 0; i < NUM_CANDIDATES; i++) {
        printf("%s: %d votes\n", candidates[i].name, candidates[i].votes);
    }
}

void castVote(char candidate) {
    for (int i = 0; i < NUM_CANDIDATES; i++) {
        if (strcmp(candidates[i].name, candidate) == 0) {
            candidates[i].votes++;
            break;
        }
    }
}

int main() {
    time_t t = time(NULL);
    srand(t);

    // Simulate voting
    castVote("John Doe");
    castVote("Jane Doe");
    castVote("Bill Smith");
    castVote("Mary Johnson");
    castVote("Alex Rodriguez");

    // Print results
    printCandidates();

    return 0;
}