//GEMINI-pro DATASET v1.0 Category: Electronic Voting System ; Style: statistical
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <sys/types.h>
#include <sys/stat.h>
#include <unistd.h>

#define MAX_CANDIDATES 10
#define MAX_VOTERS 1000

typedef struct {
    char name[20];
    int votes;
} candidate_t;

typedef struct {
    char name[20];
    int voted;
} voter_t;

candidate_t candidates[MAX_CANDIDATES];
voter_t voters[MAX_VOTERS];

int num_candidates;
int num_voters;

void init_candidates() {
    num_candidates = 0;
    strcpy(candidates[0].name, "Candidate 1");
    candidates[0].votes = 0;
    strcpy(candidates[1].name, "Candidate 2");
    candidates[1].votes = 0;
    strcpy(candidates[2].name, "Candidate 3");
    candidates[2].votes = 0;
}

void init_voters() {
    num_voters = 0;
    strcpy(voters[0].name, "Voter 1");
    voters[0].voted = 0;
    strcpy(voters[1].name, "Voter 2");
    voters[1].voted = 0;
    strcpy(voters[2].name, "Voter 3");
    voters[2].voted = 0;
}

void print_candidates() {
    int i;

    printf("Candidates:\n");
    for (i = 0; i < num_candidates; i++) {
        printf("%s: %d votes\n", candidates[i].name, candidates[i].votes);
    }
}

void print_voters() {
    int i;

    printf("Voters:\n");
    for (i = 0; i < num_voters; i++) {
        printf("%s: %d voted\n", voters[i].name, voters[i].voted);
    }
}

void vote(int voter_index, int candidate_index) {
    if (voters[voter_index].voted == 1) {
        printf("Error: voter has already voted\n");
        return;
    }

    candidates[candidate_index].votes++;
    voters[voter_index].voted = 1;
}

int main() {
    int i;

    init_candidates();
    init_voters();

    // simulate voting
    vote(0, 0);
    vote(1, 1);
    vote(2, 2);

    // print results
    print_candidates();
    print_voters();

    return 0;
}