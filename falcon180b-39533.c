//Falcon-180B DATASET v1.0 Category: Electronic Voting System ; Style: rigorous
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <time.h>

#define MAX_CANDIDATES 10
#define MAX_VOTERS 1000
#define MAX_VOTE_OPTIONS 5

typedef struct {
    char name[50];
    int votes;
} candidate;

typedef struct {
    int voter_id;
    int vote_option;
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

void add_vote(int voter_id, int vote_option) {
    votes[num_voters].voter_id = voter_id;
    votes[num_voters].vote_option = vote_option;
    num_voters++;
}

void print_candidates() {
    printf("Candidates:\n");
    for (int i = 0; i < num_candidates; i++) {
        printf("%d. %s: %d votes\n", i+1, candidates[i].name, candidates[i].votes);
    }
}

void print_votes() {
    printf("Votes:\n");
    for (int i = 0; i < num_voters; i++) {
        printf("Voter %d voted for option %d\n", votes[i].voter_id, votes[i].vote_option);
    }
}

int main() {
    srand(time(NULL));
    add_candidate("John");
    add_candidate("Jane");
    add_candidate("Bob");
    add_candidate("Alice");
    add_candidate("Charlie");

    add_vote(1, 1);
    add_vote(2, 2);
    add_vote(3, 3);
    add_vote(4, 1);
    add_vote(5, 2);

    print_candidates();
    print_votes();

    return 0;
}