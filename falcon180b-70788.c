//Falcon-180B DATASET v1.0 Category: Electronic Voting System ; Style: puzzling
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define NUM_CANDIDATES 5
#define NUM_VOTERS 100

typedef struct {
    char name[50];
    int votes;
} candidate_t;

candidate_t candidates[NUM_CANDIDATES];

void init_candidates() {
    for (int i = 0; i < NUM_CANDIDATES; i++) {
        candidates[i].votes = 0;
        sprintf(candidates[i].name, "Candidate %d", i + 1);
    }
}

void print_candidates() {
    for (int i = 0; i < NUM_CANDIDATES; i++) {
        printf("%s: %d votes\n", candidates[i].name, candidates[i].votes);
    }
}

void vote(int candidate_index) {
    for (int i = 0; i < NUM_CANDIDATES; i++) {
        if (i == candidate_index) {
            candidates[i].votes++;
        } else {
            candidates[i].votes--;
        }
    }
}

int main() {
    srand(time(NULL));

    init_candidates();

    for (int i = 0; i < NUM_VOTERS; i++) {
        int candidate_index = rand() % NUM_CANDIDATES;
        vote(candidate_index);
    }

    print_candidates();

    return 0;
}