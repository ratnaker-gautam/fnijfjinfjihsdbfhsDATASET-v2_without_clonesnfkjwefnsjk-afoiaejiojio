//GEMINI-pro DATASET v1.0 Category: Electronic Voting System ; Style: visionary
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

// Constants
#define MAX_CANDIDATES 10
#define MAX_VOTERS 100
#define MAX_VOTES_PER_VOTER 10

// Data structures
typedef struct {
    char name[50];
    int votes;
} Candidate;

typedef struct {
    int id;
    int votes_cast[MAX_CANDIDATES];
} Voter;

// Global variables
Candidate candidates[MAX_CANDIDATES];
Voter voters[MAX_VOTERS];
int num_candidates;
int num_voters;

// Function prototypes
void register_candidate(char *name);
void cast_vote(int voter_id, int candidate_id);
void count_votes();
void print_results();

// Main function
int main() {
    // Initialize the system
    num_candidates = 0;
    num_voters = 0;

    // Register candidates
    register_candidate("Alice");
    register_candidate("Bob");
    register_candidate("Carol");

    // Cast votes
    cast_vote(1, 1);
    cast_vote(2, 2);
    cast_vote(3, 3);

    // Count votes
    count_votes();

    // Print results
    print_results();

    return 0;
}

// Function definitions
void register_candidate(char *name) {
    if (num_candidates >= MAX_CANDIDATES) {
        printf("Error: Too many candidates.\n");
        return;
    }

    strcpy(candidates[num_candidates].name, name);
    candidates[num_candidates].votes = 0;
    num_candidates++;
}

void cast_vote(int voter_id, int candidate_id) {
    if (voter_id < 1 || voter_id > MAX_VOTERS) {
        printf("Error: Invalid voter ID.\n");
        return;
    }

    if (candidate_id < 1 || candidate_id > MAX_CANDIDATES) {
        printf("Error: Invalid candidate ID.\n");
        return;
    }

    if (voters[voter_id - 1].votes_cast[candidate_id - 1] == 1) {
        printf("Error: Voter has already voted for this candidate.\n");
        return;
    }

    voters[voter_id - 1].votes_cast[candidate_id - 1] = 1;
}

void count_votes() {
    for (int i = 0; i < num_candidates; i++) {
        for (int j = 0; j < num_voters; j++) {
            candidates[i].votes += voters[j].votes_cast[i];
        }
    }
}

void print_results() {
    printf("Election results:\n");

    for (int i = 0; i < num_candidates; i++) {
        printf("%s: %d votes\n", candidates[i].name, candidates[i].votes);
    }

    int winner_id = 0;
    int max_votes = 0;

    for (int i = 0; i < num_candidates; i++) {
        if (candidates[i].votes > max_votes) {
            winner_id = i;
            max_votes = candidates[i].votes;
        }
    }

    printf("The winner is: %s\n", candidates[winner_id].name);
}