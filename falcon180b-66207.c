//Falcon-180B DATASET v1.0 Category: Electronic Voting System ; Style: puzzling
#include <stdio.h>
#include <stdlib.h>

#define MAX_CANDIDATES 10
#define MAX_VOTERS 1000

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

void init_candidates() {
    int i;
    for (i = 0; i < MAX_CANDIDATES; i++) {
        candidates[i].votes = 0;
    }
}

void init_voters() {
    int i;
    for (i = 0; i < MAX_VOTERS; i++) {
        voters[i].voted = 0;
    }
}

void add_candidate(char* name) {
    int i;
    for (i = 0; i < MAX_CANDIDATES; i++) {
        if (candidates[i].votes == 0) {
            strcpy(candidates[i].name, name);
            break;
        }
    }
}

void vote(int voter_id, int candidate_id) {
    voters[voter_id].voted = 1;
    candidates[candidate_id].votes++;
}

void print_results() {
    int i, j;
    for (i = 0; i < MAX_CANDIDATES; i++) {
        if (candidates[i].votes > 0) {
            printf("%s: %d votes\n", candidates[i].name, candidates[i].votes);
        }
    }
}

int main() {
    init_candidates();
    init_voters();

    add_candidate("Alice");
    add_candidate("Bob");
    add_candidate("Charlie");

    vote(1, 0);
    vote(2, 1);
    vote(3, 2);

    print_results();

    return 0;
}