//GEMINI-pro DATASET v1.0 Category: Electronic Voting System ; Style: energetic
#include <stdio.h>
#include <stdlib.h>
#include <stdbool.h>

// Define the number of candidates and voters
#define NUM_CANDIDATES 5
#define NUM_VOTERS 100

// Define the candidate names
char *candidate_names[] = {
    "Alice",
    "Bob",
    "Carol",
    "Dave",
    "Eve"
};

// Define the voter names
char *voter_names[] = {
    "A",
    "B",
    "C",
    "D",
    "E",
    "F",
    "G",
    "H",
    "I",
    "J",
    "K",
    "L",
    "M",
    "N",
    "O",
    "P",
    "Q",
    "R",
    "S",
    "T",
    "U",
    "V",
    "W",
    "X",
    "Y",
    "Z"
};

// Define the vote structure
typedef struct vote {
    int candidate_id;
    bool is_valid;
} vote;

// Define the function to cast a vote
int cast_vote(vote *votes, int voter_count, int candidate_id) {
    if (candidate_id < 0 || candidate_id >= NUM_CANDIDATES) {
        fprintf(stderr, "Invalid candidate ID: %d\n", candidate_id);
        return -1;
    }

    votes[voter_count].candidate_id = candidate_id;
    votes[voter_count].is_valid = true;
    return 0;
}

// Define the function to count the votes
int count_votes(vote *votes, int voter_count) {
    int vote_counts[NUM_CANDIDATES];
    for (int i = 0; i < NUM_CANDIDATES; i++) {
        vote_counts[i] = 0;
    }

    for (int i = 0; i < voter_count; i++) {
        if (votes[i].is_valid) {
            vote_counts[votes[i].candidate_id]++;
        }
    }

    int max_vote_count = 0;
    int winner_id = -1;
    for (int i = 0; i < NUM_CANDIDATES; i++) {
        if (vote_counts[i] > max_vote_count) {
            max_vote_count = vote_counts[i];
            winner_id = i;
        }
    }

    return winner_id;
}

// Define the main function
int main() {
    // Create an array of votes
    vote votes[NUM_VOTERS];

    // Cast votes
    int num_votes = 0;
    for (int i = 0; i < NUM_VOTERS; i++) {
        if (cast_vote(votes, num_votes, i % NUM_CANDIDATES) == 0) {
            num_votes++;
        }
    }

    // Count the votes
    int winner_id = count_votes(votes, num_votes);

    // Print the winner
    if (winner_id == -1) {
        fprintf(stderr, "No winner was determined.\n");
    } else {
        printf("The winner is: %s\n", candidate_names[winner_id]);
    }

    return 0;
}