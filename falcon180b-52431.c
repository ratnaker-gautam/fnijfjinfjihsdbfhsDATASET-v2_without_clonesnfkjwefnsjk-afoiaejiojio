//Falcon-180B DATASET v1.0 Category: Electronic Voting System ; Style: scalable
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_CANDIDATES 10
#define MAX_VOTERS 1000

typedef struct {
    char name[50];
    int votes;
} candidate;

typedef struct {
    int voter_id;
    int voted_candidate;
} vote;

candidate candidates[MAX_CANDIDATES];
vote votes[MAX_VOTERS];
int num_candidates, num_voters;

void add_candidate(char* name) {
    if (num_candidates >= MAX_CANDIDATES) {
        printf("Error: Maximum number of candidates reached.\n");
        return;
    }
    strcpy(candidates[num_candidates].name, name);
    candidates[num_candidates].votes = 0;
    num_candidates++;
}

void vote_candidate(int voter_id, int candidate_id) {
    if (candidate_id < 0 || candidate_id >= num_candidates) {
        printf("Error: Invalid candidate ID.\n");
        return;
    }
    for (int i = 0; i < num_voters; i++) {
        if (votes[i].voter_id == voter_id) {
            printf("Error: Voter has already voted.\n");
            return;
        }
    }
    votes[num_voters].voter_id = voter_id;
    votes[num_voters].voted_candidate = candidate_id;
    num_voters++;
}

void display_results() {
    printf("Election Results:\n");
    for (int i = 0; i < num_candidates; i++) {
        printf("%s: %d votes\n", candidates[i].name, candidates[i].votes);
    }
}

int main() {
    add_candidate("Candidate 1");
    add_candidate("Candidate 2");
    add_candidate("Candidate 3");
    add_candidate("Candidate 4");
    add_candidate("Candidate 5");

    vote_candidate(1, 0);
    vote_candidate(2, 1);
    vote_candidate(3, 0);
    vote_candidate(4, 2);
    vote_candidate(5, 1);

    display_results();

    return 0;
}