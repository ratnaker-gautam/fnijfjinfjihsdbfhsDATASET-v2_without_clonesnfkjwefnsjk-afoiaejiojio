//Falcon-180B DATASET v1.0 Category: Electronic Voting System ; Style: Alan Turing
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>
#include <time.h>

#define MAX_CANDIDATES 10
#define MAX_VOTERS 1000
#define MAX_VOTES_PER_VOTER 10

typedef struct {
    char name[50];
    int votes;
} candidate_t;

typedef struct {
    char name[50];
    int votes[MAX_CANDIDATES];
} voter_t;

candidate_t candidates[MAX_CANDIDATES];
voter_t voters[MAX_VOTERS];
int num_candidates = 0;
int num_voters = 0;

void add_candidate(char* name) {
    strcpy(candidates[num_candidates].name, name);
    candidates[num_candidates].votes = 0;
    num_candidates++;
}

void add_voter(char* name) {
    strcpy(voters[num_voters].name, name);
    memset(voters[num_voters].votes, 0, sizeof(voters[num_voters].votes));
    num_voters++;
}

void cast_vote(int voter_id, int candidate_id) {
    if (voter_id >= 0 && voter_id < num_voters) {
        if (candidate_id >= 0 && candidate_id < num_candidates) {
            voters[voter_id].votes[candidate_id]++;
            candidates[candidate_id].votes++;
        }
    }
}

void print_results() {
    printf("Election Results:\n");
    for (int i = 0; i < num_candidates; i++) {
        printf("%s: %d votes\n", candidates[i].name, candidates[i].votes);
    }
}

int main() {
    srand(time(NULL));

    add_candidate("Alice");
    add_candidate("Bob");
    add_candidate("Charlie");

    add_voter("John");
    add_voter("Jane");

    cast_vote(0, 0);
    cast_vote(0, 1);
    cast_vote(0, 2);

    cast_vote(1, 0);
    cast_vote(1, 1);
    cast_vote(1, 2);

    print_results();

    return 0;
}