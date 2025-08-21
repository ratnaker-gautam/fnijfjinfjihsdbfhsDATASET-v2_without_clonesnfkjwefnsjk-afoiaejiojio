//Falcon-180B DATASET v1.0 Category: Electronic Voting System ; Style: surrealist
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define MAX_CANDIDATES 10
#define MAX_VOTERS 100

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
    strcpy(candidates[num_candidates].name, name);
    candidates[num_candidates].votes = 0;
    num_candidates++;
}

void add_voter(int id) {
    votes[num_voters].voter_id = id;
    num_voters++;
}

void cast_vote(int voter_id, int candidate_id) {
    for (int i = 0; i < num_voters; i++) {
        if (votes[i].voter_id == voter_id) {
            votes[i].candidate_id = candidate_id;
            break;
        }
    }
}

void count_votes() {
    for (int i = 0; i < num_candidates; i++) {
        candidates[i].votes = 0;
    }

    for (int i = 0; i < num_voters; i++) {
        candidates[votes[i].candidate_id].votes++;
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

    add_voter(1);
    add_voter(2);
    add_voter(3);

    cast_vote(1, 0);
    cast_vote(2, 1);
    cast_vote(3, 2);

    count_votes();
    print_results();

    return 0;
}