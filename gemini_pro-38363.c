//GEMINI-pro DATASET v1.0 Category: Electronic Voting System ; Style: mathematical
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <math.h>

// Define the maximum number of candidates and voters
#define MAX_CANDIDATES 10
#define MAX_VOTERS 100

// Define the data structures
typedef struct {
    char name[50];
    int votes;
} Candidate;

typedef struct {
    char name[50];
    int candidate_id;
} Voter;

// Declare the global variables
Candidate candidates[MAX_CANDIDATES];
Voter voters[MAX_VOTERS];
int num_candidates;
int num_voters;

// Function to initialize the election
void initialize_election() {
    // Initialize the candidates
    strcpy(candidates[0].name, "Candidate 1");
    candidates[0].votes = 0;
    strcpy(candidates[1].name, "Candidate 2");
    candidates[1].votes = 0;
    strcpy(candidates[2].name, "Candidate 3");
    candidates[2].votes = 0;

    // Initialize the voters
    strcpy(voters[0].name, "Voter 1");
    voters[0].candidate_id = 0;
    strcpy(voters[1].name, "Voter 2");
    voters[1].candidate_id = 1;
    strcpy(voters[2].name, "Voter 3");
    voters[2].candidate_id = 2;

    // Set the number of candidates and voters
    num_candidates = 3;
    num_voters = 3;
}

// Function to cast a vote
void cast_vote(int voter_id, int candidate_id) {
    // Increment the vote count for the candidate
    candidates[candidate_id].votes++;

    // Set the candidate ID for the voter
    voters[voter_id].candidate_id = candidate_id;
}

// Function to count the votes
void count_votes() {
    // Iterate over the candidates
    for (int i = 0; i < num_candidates; i++) {
        // Print the candidate's name and vote count
        printf("%s: %d votes\n", candidates[i].name, candidates[i].votes);
    }
}

// Function to determine the winner
Candidate determine_winner() {
    // Initialize the winner to the first candidate
    Candidate winner = candidates[0];

    // Iterate over the remaining candidates
    for (int i = 1; i < num_candidates; i++) {
        // If the current candidate has more votes than the winner, update the winner
        if (candidates[i].votes > winner.votes) {
            winner = candidates[i];
        }
    }

    // Return the winner
    return winner;
}

// Main function
int main() {
    // Initialize the election
    initialize_election();

    // Cast the votes
    cast_vote(0, 0);
    cast_vote(1, 1);
    cast_vote(2, 2);

    // Count the votes
    count_votes();

    // Determine the winner
    Candidate winner = determine_winner();

    // Print the winner's name
    printf("The winner is %s.\n", winner.name);

    return 0;
}