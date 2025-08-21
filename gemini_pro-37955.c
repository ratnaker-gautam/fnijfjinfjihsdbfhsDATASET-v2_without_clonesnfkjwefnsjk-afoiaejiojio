//GEMINI-pro DATASET v1.0 Category: Electronic Voting System ; Style: configurable
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_CANDIDATES 10
#define MAX_VOTERS 100

typedef struct {
    char name[50];
    int votes;
} candidate;

typedef struct {
    int id;
    int voted;
} voter;

candidate candidates[MAX_CANDIDATES];
voter voters[MAX_VOTERS];

int num_candidates;
int num_voters;

void add_candidate(char *name) {
    if (num_candidates >= MAX_CANDIDATES) {
        printf("Error: Maximum number of candidates reached.\n");
        return;
    }

    strcpy(candidates[num_candidates].name, name);
    candidates[num_candidates].votes = 0;
    num_candidates++;
}

void add_voter(int id) {
    if (num_voters >= MAX_VOTERS) {
        printf("Error: Maximum number of voters reached.\n");
        return;
    }

    voters[num_voters].id = id;
    voters[num_voters].voted = 0;
    num_voters++;
}

void vote(int voter_id, int candidate_index) {
    if (voter_id < 0 || voter_id >= num_voters) {
        printf("Error: Invalid voter ID.\n");
        return;
    }

    if (candidate_index < 0 || candidate_index >= num_candidates) {
        printf("Error: Invalid candidate index.\n");
        return;
    }

    if (voters[voter_id].voted) {
        printf("Error: Voter has already voted.\n");
        return;
    }

    candidates[candidate_index].votes++;
    voters[voter_id].voted = 1;
}

void print_results() {
    printf("Election Results:\n\n");
    for (int i = 0; i < num_candidates; i++) {
        printf("%s: %d votes\n", candidates[i].name, candidates[i].votes);
    }

    printf("\n");
}

int main() {
    // Add candidates
    add_candidate("John Smith");
    add_candidate("Jane Doe");
    add_candidate("Bob Jones");

    // Add voters
    add_voter(1);
    add_voter(2);
    add_voter(3);

    // Vote
    vote(1, 0); // John Smith
    vote(2, 1); // Jane Doe
    vote(3, 2); // Bob Jones

    // Print results
    print_results();

    return 0;
}