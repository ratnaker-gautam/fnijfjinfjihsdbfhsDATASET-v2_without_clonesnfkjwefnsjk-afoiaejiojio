//Falcon-180B DATASET v1.0 Category: Electronic Voting System ; Style: unmistakable
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_CANDIDATES 10
#define MAX_VOTERS 1000

typedef struct {
    char name[50];
    int votes;
} Candidate;

typedef struct {
    char name[50];
    int vote;
} Voter;

Candidate candidates[MAX_CANDIDATES];
Voter voters[MAX_VOTERS];
int num_candidates = 0;
int num_voters = 0;

void add_candidate(char* name) {
    strcpy(candidates[num_candidates].name, name);
    candidates[num_candidates].votes = 0;
    num_candidates++;
}

void add_voter(char* name) {
    strcpy(voters[num_voters].name, name);
    num_voters++;
}

void vote(int voter_id, int candidate_id) {
    voters[voter_id-1].vote = candidate_id;
}

void count_votes() {
    for (int i = 0; i < num_candidates; i++) {
        candidates[i].votes = 0;
    }

    for (int i = 0; i < num_voters; i++) {
        int candidate_id = voters[i].vote;
        if (candidate_id >= 0 && candidate_id < num_candidates) {
            candidates[candidate_id].votes++;
        }
    }
}

void print_results() {
    printf("Election results:\n");
    for (int i = 0; i < num_candidates; i++) {
        printf("%s: %d votes\n", candidates[i].name, candidates[i].votes);
    }
}

int main() {
    add_candidate("Candidate 1");
    add_candidate("Candidate 2");
    add_candidate("Candidate 3");

    add_voter("Voter 1");
    add_voter("Voter 2");
    add_voter("Voter 3");

    vote(1, 0);
    vote(2, 1);
    vote(3, 2);

    count_votes();
    print_results();

    return 0;
}