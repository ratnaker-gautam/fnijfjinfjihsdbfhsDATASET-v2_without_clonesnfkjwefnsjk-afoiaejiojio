//Falcon-180B DATASET v1.0 Category: Electronic Voting System ; Style: realistic
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_CANDIDATES 5
#define MAX_VOTERS 1000
#define MAX_NAME_LENGTH 50
#define MAX_VOTE_COUNT 10000

typedef struct {
    char name[MAX_NAME_LENGTH];
    int vote_count;
} candidate_t;

typedef struct {
    int candidate_index;
} vote_t;

candidate_t candidates[MAX_CANDIDATES];
vote_t votes[MAX_VOTERS];
int num_candidates = 0;
int num_voters = 0;

void add_candidate(char* name) {
    if (num_candidates >= MAX_CANDIDATES) {
        printf("Error: Maximum number of candidates reached.\n");
        return;
    }

    strcpy(candidates[num_candidates].name, name);
    candidates[num_candidates].vote_count = 0;
    num_candidates++;
}

void add_vote(int candidate_index) {
    if (num_voters >= MAX_VOTERS) {
        printf("Error: Maximum number of voters reached.\n");
        return;
    }

    votes[num_voters].candidate_index = candidate_index;
    num_voters++;
}

void print_candidates() {
    printf("Candidates:\n");
    for (int i = 0; i < num_candidates; i++) {
        printf("%d. %s\n", i + 1, candidates[i].name);
    }
}

void print_votes() {
    printf("Votes:\n");
    for (int i = 0; i < num_voters; i++) {
        printf("%d. Voted for candidate %d\n", i + 1, votes[i].candidate_index + 1);
    }
}

void count_votes() {
    for (int i = 0; i < num_voters; i++) {
        candidates[votes[i].candidate_index].vote_count++;
    }
}

int main() {
    add_candidate("Alice");
    add_candidate("Bob");
    add_candidate("Charlie");

    add_vote(0);
    add_vote(1);
    add_vote(0);
    add_vote(2);

    print_candidates();
    print_votes();

    count_votes();

    printf("Vote count:\n");
    for (int i = 0; i < num_candidates; i++) {
        printf("%s: %d\n", candidates[i].name, candidates[i].vote_count);
    }

    return 0;
}