//Falcon-180B DATASET v1.0 Category: Electronic Voting System ; Style: statistical
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define NUM_CANDIDATES 5
#define NUM_VOTERS 100

typedef struct {
    char name[50];
    int votes[NUM_CANDIDATES];
} Voter;

void init_voters(Voter* voters) {
    for (int i = 0; i < NUM_VOTERS; i++) {
        sprintf(voters[i].name, "Voter %d", i+1);
        for (int j = 0; j < NUM_CANDIDATES; j++) {
            voters[i].votes[j] = 0;
        }
    }
}

void print_voter(Voter voter) {
    printf("Name: %s\n", voter.name);
    for (int i = 0; i < NUM_CANDIDATES; i++) {
        printf("Votes for %s: %d\n", "Candidate", i+1, voter.votes[i]);
    }
}

void cast_vote(Voter* voters, int voter_id, int candidate_id) {
    printf("Voter %d has cast a vote for Candidate %d.\n", voter_id+1, candidate_id+1);
    voters[voter_id].votes[candidate_id]++;
}

void tally_votes(Voter* voters) {
    for (int i = 0; i < NUM_CANDIDATES; i++) {
        int total_votes = 0;
        for (int j = 0; j < NUM_VOTERS; j++) {
            total_votes += voters[j].votes[i];
        }
        printf("Total votes for Candidate %d: %d\n", i+1, total_votes);
    }
}

int main() {
    Voter voters[NUM_VOTERS];
    init_voters(voters);

    int voter_id = 0;
    while (voter_id < NUM_VOTERS) {
        int candidate_id = rand() % NUM_CANDIDATES;
        cast_vote(voters, voter_id, candidate_id);
        voter_id++;
    }

    tally_votes(voters);

    for (int i = 0; i < NUM_VOTERS; i++) {
        print_voter(voters[i]);
    }

    return 0;
}