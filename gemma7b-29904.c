//Gemma-7B DATASET v1.0 Category: Electronic Voting System ; Style: ultraprecise
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define MAX_CANDIDATES 5
#define MAX_VOTES 100

typedef struct Candidate {
    char name[20];
    int votes;
} Candidate;

Candidate candidates[MAX_CANDIDATES];

void vote(int voter_id, int candidate_id) {
    candidates[candidate_id].votes++;
}

int main() {
    int i, j, voter_id, candidate_id, total_votes = 0;

    // Seed random number generator
    srand(time(NULL));

    // Create candidates
    for (i = 0; i < MAX_CANDIDATES; i++) {
        candidates[i].name[0] = 'A' + i;
        candidates[i].votes = 0;
    }

    // Simulate voters
    for (j = 0; j < MAX_VOTES; j++) {
        voter_id = rand() % MAX_CANDIDATES;
        candidate_id = rand() % MAX_CANDIDATES;
        vote(voter_id, candidate_id);
    }

    // Print results
    for (i = 0; i < MAX_CANDIDATES; i++) {
        printf("%s has received %d votes\n", candidates[i].name, candidates[i].votes);
    }

    // Calculate total votes
    for (i = 0; i < MAX_CANDIDATES; i++) {
        total_votes += candidates[i].votes;
    }

    // Print total votes
    printf("Total number of votes: %d\n", total_votes);

    return 0;
}