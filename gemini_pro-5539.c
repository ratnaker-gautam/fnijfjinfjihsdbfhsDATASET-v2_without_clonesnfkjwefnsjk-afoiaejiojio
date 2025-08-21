//GEMINI-pro DATASET v1.0 Category: Electronic Voting System ; Style: ultraprecise
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_VOTERS 1000
#define MAX_CANDIDATES 10

typedef struct {
    char name[50];
    int votes;
} Candidate;

typedef struct {
    int id;
    char name[50];
    int voted;
} Voter;

Candidate candidates[MAX_CANDIDATES];
Voter voters[MAX_VOTERS];
int num_candidates;
int num_voters;

void add_candidate(char *name) {
    if (num_candidates == MAX_CANDIDATES) {
        fprintf(stderr, "Error: Maximum number of candidates reached.\n");
        return;
    }
    strcpy(candidates[num_candidates].name, name);
    candidates[num_candidates].votes = 0;
    num_candidates++;
}

void add_voter(int id, char *name) {
    if (num_voters == MAX_VOTERS) {
        fprintf(stderr, "Error: Maximum number of voters reached.\n");
        return;
    }
    voters[num_voters].id = id;
    strcpy(voters[num_voters].name, name);
    voters[num_voters].voted = 0;
    num_voters++;
}

void vote(int voter_id, int candidate_index) {
    if (voter_id < 0 || voter_id >= num_voters) {
        fprintf(stderr, "Error: Invalid voter ID.\n");
        return;
    }
    if (candidate_index < 0 || candidate_index >= num_candidates) {
        fprintf(stderr, "Error: Invalid candidate index.\n");
        return;
    }
    if (voters[voter_id].voted) {
        fprintf(stderr, "Error: Voter has already voted.\n");
        return;
    }
    candidates[candidate_index].votes++;
    voters[voter_id].voted = 1;
}

void print_results() {
    for (int i = 0; i < num_candidates; i++) {
        printf("%s: %d votes\n", candidates[i].name, candidates[i].votes);
    }
}

int main() {
    // Add some candidates
    add_candidate("John Doe");
    add_candidate("Jane Smith");
    add_candidate("Bill Jones");

    // Add some voters
    add_voter(1, "Alice");
    add_voter(2, "Bob");
    add_voter(3, "Carol");

    // Cast some votes
    vote(1, 0);  // Alice votes for John Doe
    vote(2, 1);  // Bob votes for Jane Smith
    vote(3, 2);  // Carol votes for Bill Jones

    // Print the results
    print_results();

    return 0;
}