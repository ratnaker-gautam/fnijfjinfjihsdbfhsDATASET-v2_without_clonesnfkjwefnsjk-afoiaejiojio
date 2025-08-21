//GEMINI-pro DATASET v1.0 Category: Electronic Voting System ; Style: Linus Torvalds
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

// Define the maximum number of candidates and voters
#define MAX_CANDIDATES 10
#define MAX_VOTERS 100

// Define the structure of a candidate
typedef struct {
    char name[50];
    int votes;
} Candidate;

// Define the structure of a voter
typedef struct {
    int id;
    int voted;
} Voter;

// Define the global variables
Candidate candidates[MAX_CANDIDATES];
Voter voters[MAX_VOTERS];
int num_candidates;
int num_voters;

// Function to initialize the election system
void initialize_election() {
    // Initialize the candidates
    strcpy(candidates[0].name, "Candidate 1");
    candidates[0].votes = 0;
    strcpy(candidates[1].name, "Candidate 2");
    candidates[1].votes = 0;
    // ...

    // Initialize the voters
    for (int i = 0; i < num_voters; i++) {
        voters[i].id = i;
        voters[i].voted = 0;
    }
}

// Function to allow a voter to vote
void vote(int voter_id, int candidate_id) {
    // Check if the voter has already voted
    if (voters[voter_id].voted) {
        printf("Error: Voter has already voted.\n");
        return;
    }

    // Check if the candidate is valid
    if (candidate_id < 0 || candidate_id >= num_candidates) {
        printf("Error: Invalid candidate ID.\n");
        return;
    }

    // Increment the candidate's vote count
    candidates[candidate_id].votes++;

    // Mark the voter as having voted
    voters[voter_id].voted = 1;
}

// Function to count the votes
void count_votes() {
    // Initialize the vote count for each candidate
    int vote_counts[MAX_CANDIDATES];
    for (int i = 0; i < num_candidates; i++) {
        vote_counts[i] = 0;
    }

    // Count the votes
    for (int i = 0; i < num_voters; i++) {
        int candidate_id = voters[i].id;
        vote_counts[candidate_id]++;
    }

    // Find the winner
    int winner_id = -1;
    int max_votes = -1;
    for (int i = 0; i < num_candidates; i++) {
        if (vote_counts[i] > max_votes) {
            winner_id = i;
            max_votes = vote_counts[i];
        }
    }

    // Print the winner
    printf("Winner: %s\n", candidates[winner_id].name);
}

int main() {
    // Initialize the election system
    initialize_election();

    // Allow voters to vote
    vote(0, 0);
    vote(1, 1);
    // ...

    // Count the votes
    count_votes();

    return 0;
}