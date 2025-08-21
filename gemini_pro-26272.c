//GEMINI-pro DATASET v1.0 Category: Electronic Voting System ; Style: safe
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

// Define the maximum number of candidates and voters
#define MAX_CANDIDATES 10
#define MAX_VOTERS 100

// Define the data structures for the candidates and voters
typedef struct {
    char name[50];
    int votes;
} candidate_t;

typedef struct {
    char name[50];
    int voted;
} voter_t;

// Declare the arrays of candidates and voters
candidate_t candidates[MAX_CANDIDATES];
voter_t voters[MAX_VOTERS];

// Declare the number of candidates and voters
int num_candidates;
int num_voters;

// Function to initialize the candidates and voters
void initialize() {
    // Initialize the number of candidates and voters
    num_candidates = 0;
    num_voters = 0;

    // Add the candidates to the array
    strcpy(candidates[0].name, "Candidate 1");
    candidates[0].votes = 0;
    strcpy(candidates[1].name, "Candidate 2");
    candidates[1].votes = 0;
    strcpy(candidates[2].name, "Candidate 3");
    candidates[2].votes = 0;

    // Add the voters to the array
    strcpy(voters[0].name, "Voter 1");
    voters[0].voted = 0;
    strcpy(voters[1].name, "Voter 2");
    voters[1].voted = 0;
    strcpy(voters[2].name, "Voter 3");
    voters[2].voted = 0;
}

// Function to cast a vote
void vote(int voter_index, int candidate_index) {
    // Check if the voter has already voted
    if (voters[voter_index].voted) {
        printf("Error: Voter %s has already voted\n", voters[voter_index].name);
        return;
    }

    // Increment the vote count for the candidate
    candidates[candidate_index].votes++;

    // Mark the voter as having voted
    voters[voter_index].voted = 1;
}

// Function to print the results of the election
void print_results() {
    // Print the header
    printf("Election Results:\n");

    // Print the candidates and their vote counts
    for (int i = 0; i < num_candidates; i++) {
        printf("%s: %d votes\n", candidates[i].name, candidates[i].votes);
    }

    // Find the winner
    int max_votes = 0;
    int winner_index = -1;
    for (int i = 0; i < num_candidates; i++) {
        if (candidates[i].votes > max_votes) {
            max_votes = candidates[i].votes;
            winner_index = i;
        }
    }

    // Print the winner
    printf("Winner: %s\n", candidates[winner_index].name);
}

// Main function
int main() {
    // Initialize the candidates and voters
    initialize();

    // Cast some votes
    vote(0, 0);
    vote(1, 1);
    vote(2, 2);

    // Print the results of the election
    print_results();

    return 0;
}