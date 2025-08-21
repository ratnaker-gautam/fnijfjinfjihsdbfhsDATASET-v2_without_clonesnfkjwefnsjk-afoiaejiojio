//Falcon-180B DATASET v1.0 Category: Electronic Voting System ; Style: irregular
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_CANDIDATES 10
#define MAX_VOTERS 1000
#define MAX_NAME_LENGTH 50
#define MAX_VOTE_LENGTH MAX_CANDIDATES

typedef struct {
    char name[MAX_NAME_LENGTH];
    int votes[MAX_CANDIDATES];
} candidate_t;

typedef struct {
    char name[MAX_NAME_LENGTH];
    int vote[MAX_CANDIDATES];
} voter_t;

candidate_t candidates[MAX_CANDIDATES];
voter_t voters[MAX_VOTERS];
int num_candidates = 0;
int num_voters = 0;

void add_candidate(char* name) {
    strcpy(candidates[num_candidates].name, name);
    num_candidates++;
}

void add_voter(char* name) {
    strcpy(voters[num_voters].name, name);
    num_voters++;
}

void vote(int voter_id, int candidate_id, int vote) {
    voters[voter_id].vote[candidate_id] = vote;
}

void count_votes() {
    for (int i = 0; i < num_candidates; i++) {
        int total_votes = 0;
        for (int j = 0; j < num_voters; j++) {
            total_votes += voters[j].vote[i];
        }
        printf("%s: %d votes\n", candidates[i].name, total_votes);
    }
}

int main() {
    add_candidate("Alice");
    add_candidate("Bob");
    add_candidate("Charlie");

    add_voter("Alice");
    add_voter("Bob");
    add_voter("Charlie");

    vote(0, 0, 1);
    vote(0, 1, 0);
    vote(0, 2, 1);

    vote(1, 0, 0);
    vote(1, 1, 1);
    vote(1, 2, 0);

    vote(2, 0, 1);
    vote(2, 1, 0);
    vote(2, 2, 0);

    count_votes();

    return 0;
}