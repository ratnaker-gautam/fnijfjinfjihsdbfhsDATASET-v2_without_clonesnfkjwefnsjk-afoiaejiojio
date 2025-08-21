//Falcon-180B DATASET v1.0 Category: Electronic Voting System ; Style: visionary
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_CANDIDATES 10
#define MAX_VOTERS 1000
#define MAX_VOTES 100

// struct to hold candidate information
typedef struct {
    char name[50];
    int votes;
} candidate_t;

// struct to hold voter information
typedef struct {
    char name[50];
    int voter_id;
} voter_t;

// struct to hold vote information
typedef struct {
    int candidate_id;
    int voter_id;
} vote_t;

candidate_t candidates[MAX_CANDIDATES];
voter_t voters[MAX_VOTERS];
vote_t votes[MAX_VOTES];

int num_candidates = 0;
int num_voters = 0;
int num_votes = 0;

void add_candidate(char* name) {
    strcpy(candidates[num_candidates].name, name);
    candidates[num_candidates].votes = 0;
    num_candidates++;
}

void add_voter(char* name, int voter_id) {
    strcpy(voters[num_voters].name, name);
    voters[num_voters].voter_id = voter_id;
    num_voters++;
}

void add_vote(int candidate_id, int voter_id) {
    votes[num_votes].candidate_id = candidate_id;
    votes[num_votes].voter_id = voter_id;
    num_votes++;
}

void print_results() {
    printf("Election Results:\n");
    for (int i = 0; i < num_candidates; i++) {
        printf("%s: %d votes\n", candidates[i].name, candidates[i].votes);
    }
}

int main() {
    // add candidates
    add_candidate("Alice");
    add_candidate("Bob");
    add_candidate("Charlie");

    // add voters
    add_voter("Dave", 1);
    add_voter("Eve", 2);
    add_voter("Frank", 3);

    // add votes
    add_vote(0, 1);
    add_vote(1, 2);
    add_vote(0, 3);

    // print results
    print_results();

    return 0;
}