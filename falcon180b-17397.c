//Falcon-180B DATASET v1.0 Category: Electronic Voting System ; Style: future-proof
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <time.h>

#define MAX_CANDIDATES 10
#define MAX_VOTERS 1000
#define MAX_VOTES 10
#define MAX_VOTE_LENGTH 100

typedef struct {
    char name[MAX_VOTE_LENGTH];
    int votes;
} candidate_t;

typedef struct {
    int voter_id;
    int votes[MAX_CANDIDATES];
} voter_t;

candidate_t candidates[MAX_CANDIDATES];
voter_t voters[MAX_VOTERS];
int num_candidates = 0;
int num_voters = 0;

void add_candidate(char* name) {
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
    for (int i = 0; i < MAX_CANDIDATES; i++) {
        voters[num_voters].votes[i] = 0;
    }
    voters[num_voters].voter_id = voter_id;
    num_voters++;
}

void cast_vote(int voter_id, int candidate_id, int vote) {
    for (int i = 0; i < num_voters; i++) {
        if (voters[i].voter_id == voter_id) {
            voters[i].votes[candidate_id] = vote;
            candidates[candidate_id].votes += vote;
            break;
        }
    }
}

void print_results() {
    printf("\nElection Results:\n");
    for (int i = 0; i < num_candidates; i++) {
        printf("%s: %d votes\n", candidates[i].name, candidates[i].votes);
    }
}

int main() {
    srand(time(NULL));
    add_candidate("John Doe");
    add_candidate("Jane Doe");
    add_voter(1);
    cast_vote(1, 0, 1);
    cast_vote(1, 1, -1);
    print_results();
    return 0;
}