//Falcon-180B DATASET v1.0 Category: Electronic Voting System ; Style: satisfied
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_CANDIDATES 10
#define MAX_VOTERS 1000

typedef struct {
    char name[50];
    int votes;
} candidate;

typedef struct {
    int voter_id;
    int candidate_id;
} vote;

candidate candidates[MAX_CANDIDATES];
vote votes[MAX_VOTERS];
int num_candidates = 0;
int num_voters = 0;

void add_candidate(char* name) {
    if (num_candidates >= MAX_CANDIDATES) {
        printf("Maximum number of candidates reached.\n");
        return;
    }

    strcpy(candidates[num_candidates].name, name);
    candidates[num_candidates].votes = 0;
    num_candidates++;
}

void add_vote(int voter_id, int candidate_id) {
    if (num_voters >= MAX_VOTERS) {
        printf("Maximum number of voters reached.\n");
        return;
    }

    votes[num_voters].voter_id = voter_id;
    votes[num_voters].candidate_id = candidate_id;
    num_voters++;
}

void print_candidates() {
    printf("\nCandidates:\n");
    for (int i = 0; i < num_candidates; i++) {
        printf("%d. %s\n", i+1, candidates[i].name);
    }
}

void print_votes() {
    printf("\nVotes:\n");
    for (int i = 0; i < num_voters; i++) {
        printf("Voter %d voted for candidate %d\n", votes[i].voter_id, votes[i].candidate_id);
    }
}

void count_votes() {
    for (int i = 0; i < num_voters; i++) {
        for (int j = 0; j < num_candidates; j++) {
            if (votes[i].candidate_id == j+1) {
                candidates[j].votes++;
            }
        }
    }
}

int main() {
    add_candidate("John");
    add_candidate("Jane");
    add_candidate("Bob");

    add_vote(1, 1);
    add_vote(2, 2);
    add_vote(3, 1);

    print_candidates();
    print_votes();

    count_votes();

    print_candidates();

    return 0;
}