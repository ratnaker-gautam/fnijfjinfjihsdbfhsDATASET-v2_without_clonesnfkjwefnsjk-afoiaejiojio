//Falcon-180B DATASET v1.0 Category: Electronic Voting System ; Style: accurate
#include <stdio.h>
#include <stdlib.h>
#include <time.h>
#include <string.h>

#define MAX_CANDIDATES 10
#define MAX_VOTERS 100

typedef struct {
    char name[50];
    int votes;
} candidate_t;

typedef struct {
    int voter_id;
    int voted;
} voter_t;

candidate_t candidates[MAX_CANDIDATES];
voter_t voters[MAX_VOTERS];

void initialize_candidates() {
    int i;
    for (i = 0; i < MAX_CANDIDATES; i++) {
        candidates[i].votes = 0;
        sprintf(candidates[i].name, "Candidate %d", i + 1);
    }
}

void initialize_voters() {
    int i;
    for (i = 0; i < MAX_VOTERS; i++) {
        voters[i].voter_id = i + 1;
        voters[i].voted = 0;
    }
}

int authenticate_voter(int voter_id) {
    int i;
    for (i = 0; i < MAX_VOTERS; i++) {
        if (voters[i].voter_id == voter_id &&!voters[i].voted) {
            voters[i].voted = 1;
            return 1;
        }
    }
    return 0;
}

int cast_vote(int candidate_id) {
    int i;
    for (i = 0; i < MAX_CANDIDATES; i++) {
        if (candidates[i].votes == candidate_id) {
            candidates[i].votes++;
            return 1;
        }
    }
    return 0;
}

void print_results() {
    int i;
    for (i = 0; i < MAX_CANDIDATES; i++) {
        printf("%s: %d votes\n", candidates[i].name, candidates[i].votes);
    }
}

int main() {
    srand(time(NULL));
    initialize_candidates();
    initialize_voters();

    int num_voters = 0;
    while (num_voters < MAX_VOTERS) {
        int voter_id = rand() % MAX_VOTERS + 1;
        if (authenticate_voter(voter_id)) {
            num_voters++;
            int candidate_id = rand() % MAX_CANDIDATES;
            cast_vote(candidate_id);
        }
    }

    print_results();

    return 0;
}