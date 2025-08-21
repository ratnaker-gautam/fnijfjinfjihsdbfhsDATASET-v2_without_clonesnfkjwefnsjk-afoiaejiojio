//Code Llama-13B DATASET v1.0 Category: Electronic Voting System ; Style: statistical
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

// Define constants
#define NUM_CANDIDATES 3
#define NUM_VOTERS 100
#define VOTE_LIMIT 10

// Define data structures
typedef struct {
    int candidate_id;
    int num_votes;
} Candidate;

// Define functions
void initialize_voters(Candidate *candidates);
void cast_votes(Candidate *candidates, int num_voters);
void print_winner(Candidate *candidates);

int main() {
    // Initialize candidates
    Candidate candidates[NUM_CANDIDATES];
    for (int i = 0; i < NUM_CANDIDATES; i++) {
        candidates[i].candidate_id = i + 1;
        candidates[i].num_votes = 0;
    }

    // Initialize voters
    initialize_voters(candidates);

    // Cast votes
    cast_votes(candidates, NUM_VOTERS);

    // Print winner
    print_winner(candidates);

    return 0;
}

void initialize_voters(Candidate *candidates) {
    // Initialize random seed
    srand(time(NULL));

    // Create voter array
    int voters[NUM_VOTERS];
    for (int i = 0; i < NUM_VOTERS; i++) {
        voters[i] = i + 1;
    }

    // Shuffle voters
    for (int i = 0; i < NUM_VOTERS; i++) {
        int rand_idx = rand() % NUM_VOTERS;
        int temp = voters[i];
        voters[i] = voters[rand_idx];
        voters[rand_idx] = temp;
    }

    // Assign candidates to voters
    for (int i = 0; i < NUM_VOTERS; i++) {
        int voter_idx = voters[i];
        int candidate_idx = rand() % NUM_CANDIDATES;
        candidates[candidate_idx].num_votes++;
    }
}

void cast_votes(Candidate *candidates, int num_voters) {
    // Loop through voters
    for (int i = 0; i < num_voters; i++) {
        // Get voter's choice
        int candidate_id = rand() % NUM_CANDIDATES;

        // Update candidate's vote count
        candidates[candidate_id].num_votes++;
    }
}

void print_winner(Candidate *candidates) {
    // Find candidate with most votes
    int winner_id = 0;
    int max_votes = 0;
    for (int i = 0; i < NUM_CANDIDATES; i++) {
        if (candidates[i].num_votes > max_votes) {
            max_votes = candidates[i].num_votes;
            winner_id = i;
        }
    }

    // Print winner
    printf("The winner is candidate %d with %d votes!\n", winner_id + 1, max_votes);
}