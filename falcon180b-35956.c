//Falcon-180B DATASET v1.0 Category: Electronic Voting System ; Style: Ada Lovelace
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

enum {
    CANDIDATE_1,
    CANDIDATE_2,
    CANDIDATE_3,
    CANDIDATE_4,
    CANDIDATE_5,
    CANDIDATE_6,
    CANDIDATE_7,
    CANDIDATE_8,
    CANDIDATE_9,
    CANDIDATE_10,
    CANDIDATE_11,
    CANDIDATE_12,
    CANDIDATE_13,
    CANDIDATE_14,
    CANDIDATE_15,
    CANDIDATE_16,
    CANDIDATE_17,
    CANDIDATE_18,
    CANDIDATE_19,
    CANDIDATE_20,
    NUM_CANDIDATES
};

struct candidate {
    char name[64];
    int votes;
};

void print_candidates(struct candidate *candidates) {
    printf("Candidates:\n");
    for (int i = 0; i < NUM_CANDIDATES; i++) {
        printf("%d. %s\n", i + 1, candidates[i].name);
    }
}

void print_results(struct candidate *candidates) {
    printf("Results:\n");
    for (int i = 0; i < NUM_CANDIDATES; i++) {
        printf("%d. %s: %d votes\n", i + 1, candidates[i].name, candidates[i].votes);
    }
}

int main() {
    struct candidate candidates[NUM_CANDIDATES];

    // Initialize candidates
    for (int i = 0; i < NUM_CANDIDATES; i++) {
        sprintf(candidates[i].name, "Candidate %d", i + 1);
        candidates[i].votes = 0;
    }

    // Simulate voting
    for (int i = 0; i < 1000; i++) {
        int choice = rand() % NUM_CANDIDATES;
        candidates[choice].votes++;
    }

    // Print results
    print_candidates(candidates);
    print_results(candidates);

    return 0;
}