//GEMINI-pro DATASET v1.0 Category: Electronic Voting System ; Style: scalable
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_CANDIDATES 10
#define MAX_VOTERS 100

typedef struct Candidate {
    char name[50];
    int votes;
} Candidate;

typedef struct Voter {
    int id;
    int voted;
} Voter;

Candidate candidates[MAX_CANDIDATES];
Voter voters[MAX_VOTERS];
int num_candidates = 0;
int num_voters = 0;

void add_candidate(char *name) {
    strcpy(candidates[num_candidates].name, name);
    candidates[num_candidates].votes = 0;
    num_candidates++;
}

void add_voter(int id) {
    voters[num_voters].id = id;
    voters[num_voters].voted = 0;
    num_voters++;
}

void vote(int voter_id, int candidate_id) {
    if (voters[voter_id - 1].voted == 0) {
        candidates[candidate_id - 1].votes++;
        voters[voter_id - 1].voted = 1;
    }
}

void print_results() {
    printf("Election results:\n");
    for (int i = 0; i < num_candidates; i++) {
        printf("%s: %d votes\n", candidates[i].name, candidates[i].votes);
    }
}

int main() {
    add_candidate("John Doe");
    add_candidate("Jane Doe");
    add_candidate("Bob Smith");

    add_voter(1);
    add_voter(2);
    add_voter(3);

    vote(1, 1);
    vote(2, 2);
    vote(3, 3);

    print_results();

    return 0;
}