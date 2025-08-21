//Falcon-180B DATASET v1.0 Category: Electronic Voting System ; Style: dynamic
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>
#include <time.h>

#define MAX_CANDIDATES 10
#define MAX_VOTERS 100
#define VOTE_SUCCESS 0
#define VOTE_FAILURE 1

typedef struct {
    char name[50];
    int vote;
} candidate;

typedef struct {
    char name[50];
    int vote;
} voter;

candidate candidates[MAX_CANDIDATES];
voter voters[MAX_VOTERS];
int num_candidates = 0;
int num_voters = 0;

void add_candidate(char name[50]) {
    strcpy(candidates[num_candidates].name, name);
    num_candidates++;
}

void add_voter(char name[50]) {
    strcpy(voters[num_voters].name, name);
    num_voters++;
}

int authenticate_voter(char name[50]) {
    int i;
    for (i = 0; i < num_voters; i++) {
        if (strcmp(voters[i].name, name) == 0) {
            return i;
        }
    }
    return -1;
}

int vote(int voter_id, int candidate_id) {
    if (voter_id < 0 || voter_id >= num_voters || candidate_id < 0 || candidate_id >= num_candidates) {
        return VOTE_FAILURE;
    }
    voters[voter_id].vote = candidate_id;
    return VOTE_SUCCESS;
}

void count_votes() {
    int i, j;
    int votes[MAX_CANDIDATES] = {0};
    for (i = 0; i < num_voters; i++) {
        votes[voters[i].vote]++;
    }
    for (i = 0; i < num_candidates; i++) {
        printf("Candidate %s received %d votes\n", candidates[i].name, votes[i]);
    }
}

int main() {
    srand(time(NULL));
    add_candidate("John Doe");
    add_candidate("Jane Smith");
    add_voter("Alice");
    add_voter("Bob");
    add_voter("Charlie");
    int i;
    for (i = 0; i < 3; i++) {
        int voter_id = authenticate_voter("Alice");
        int candidate_id = rand() % num_candidates;
        vote(voter_id, candidate_id);
    }
    count_votes();
    return 0;
}