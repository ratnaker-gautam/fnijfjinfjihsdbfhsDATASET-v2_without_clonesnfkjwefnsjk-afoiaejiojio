//Falcon-180B DATASET v1.0 Category: Electronic Voting System ; Style: surrealist
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define MAX_CANDIDATES 10
#define MAX_VOTERS 1000

typedef struct {
    char name[50];
    int votes;
} candidate_t;

typedef struct {
    int voter_id;
    int voted_candidate;
} vote_t;

candidate_t candidates[MAX_CANDIDATES];
vote_t votes[MAX_VOTERS];
int num_candidates = 0;
int num_voters = 0;

void add_candidate(char name[50]) {
    if (num_candidates >= MAX_CANDIDATES) {
        printf("Error: Maximum number of candidates reached.\n");
        return;
    }

    strcpy(candidates[num_candidates].name, name);
    candidates[num_candidates].votes = 0;
    num_candidates++;
}

void add_voter(int voter_id) {
    if (num_voters >= MAX_VOTERS) {
        printf("Error: Maximum number of voters reached.\n");
        return;
    }

    votes[num_voters].voter_id = voter_id;
    votes[num_voters].voted_candidate = -1;
    num_voters++;
}

void vote(int voter_id, int candidate_index) {
    if (candidate_index < 0 || candidate_index >= num_candidates) {
        printf("Error: Invalid candidate index.\n");
        return;
    }

    if (votes[voter_id].voted_candidate!= -1) {
        printf("Error: Voter has already voted.\n");
        return;
    }

    votes[voter_id].voted_candidate = candidate_index;
    candidates[candidate_index].votes++;
}

void display_results() {
    int i, j;
    for (i = 0; i < num_candidates; i++) {
        printf("%s: %d votes\n", candidates[i].name, candidates[i].votes);
    }

    for (i = 0; i < num_voters; i++) {
        printf("Voter %d voted for candidate %d\n", votes[i].voter_id, votes[i].voted_candidate);
    }
}

int main() {
    srand(time(NULL));

    add_candidate("Alice");
    add_candidate("Bob");
    add_candidate("Charlie");

    add_voter(1);
    add_voter(2);
    add_voter(3);

    vote(1, 0);
    vote(2, 1);
    vote(3, 2);

    display_results();

    return 0;
}