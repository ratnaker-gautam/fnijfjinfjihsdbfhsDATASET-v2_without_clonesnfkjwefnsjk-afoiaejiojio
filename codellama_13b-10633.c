//Code Llama-13B DATASET v1.0 Category: Electronic Voting System ; Style: systematic
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <time.h>

#define MAX_CANDIDATES 10
#define MAX_VOTERS 100
#define MAX_VOTES 1000

typedef struct {
    char name[50];
    int votes;
} Candidate;

typedef struct {
    char name[50];
    int voted;
} Voter;

void initialize_voters(Voter* voters, int num_voters) {
    for (int i = 0; i < num_voters; i++) {
        voters[i].voted = 0;
    }
}

void initialize_candidates(Candidate* candidates, int num_candidates) {
    for (int i = 0; i < num_candidates; i++) {
        candidates[i].votes = 0;
    }
}

void cast_votes(Voter* voters, Candidate* candidates, int num_voters, int num_candidates) {
    int voter_index = 0;
    int candidate_index = 0;

    while (voter_index < num_voters) {
        if (voters[voter_index].voted == 0) {
            candidate_index = rand() % num_candidates;
            voters[voter_index].voted = 1;
            candidates[candidate_index].votes++;
        }
        voter_index++;
    }
}

void print_results(Candidate* candidates, int num_candidates) {
    for (int i = 0; i < num_candidates; i++) {
        printf("Candidate %d: %d votes\n", i, candidates[i].votes);
    }
}

int main() {
    srand(time(NULL));

    Voter voters[MAX_VOTERS];
    Candidate candidates[MAX_CANDIDATES];

    int num_voters = 100;
    int num_candidates = 10;

    initialize_voters(voters, num_voters);
    initialize_candidates(candidates, num_candidates);

    cast_votes(voters, candidates, num_voters, num_candidates);

    print_results(candidates, num_candidates);

    return 0;
}