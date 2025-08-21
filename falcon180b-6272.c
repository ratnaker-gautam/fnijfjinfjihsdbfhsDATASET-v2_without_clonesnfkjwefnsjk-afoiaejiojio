//Falcon-180B DATASET v1.0 Category: Electronic Voting System ; Style: protected
#include <stdio.h>
#include <stdlib.h>
#include <time.h>
#include <string.h>

#define MAX_CANDIDATES 10
#define MAX_VOTERS 100
#define MAX_VOTES_PER_VOTER 1

typedef struct {
    char name[50];
    int votes[MAX_CANDIDATES];
} candidate_t;

typedef struct {
    char name[50];
    int vote;
} voter_t;

candidate_t candidates[MAX_CANDIDATES];
voter_t voters[MAX_VOTERS];
int num_candidates = 0;
int num_voters = 0;

void add_candidate(char* name) {
    strcpy(candidates[num_candidates].name, name);
    for (int i = 0; i < MAX_CANDIDATES; i++) {
        candidates[num_candidates].votes[i] = 0;
    }
    num_candidates++;
}

void add_voter(char* name) {
    strcpy(voters[num_voters].name, name);
    num_voters++;
}

void cast_vote(int voter_id, int candidate_id, int vote) {
    for (int i = 0; i < num_candidates; i++) {
        if (strcmp(candidates[i].name, candidates[candidate_id].name) == 0) {
            candidates[i].votes[candidate_id] += vote;
            break;
        }
    }
    for (int i = 0; i < num_voters; i++) {
        if (strcmp(voters[i].name, voters[voter_id].name) == 0) {
            voters[i].vote = candidate_id;
            break;
        }
    }
}

void print_results() {
    for (int i = 0; i < num_candidates; i++) {
        printf("%s: %d votes\n", candidates[i].name, candidates[i].votes[i]);
    }
}

int main() {
    srand(time(NULL));
    add_candidate("Candidate A");
    add_candidate("Candidate B");
    add_candidate("Candidate C");

    add_voter("Voter 1");
    add_voter("Voter 2");
    add_voter("Voter 3");

    cast_vote(0, 0, 1);
    cast_vote(1, 1, 1);
    cast_vote(2, 2, 1);

    print_results();

    return 0;
}