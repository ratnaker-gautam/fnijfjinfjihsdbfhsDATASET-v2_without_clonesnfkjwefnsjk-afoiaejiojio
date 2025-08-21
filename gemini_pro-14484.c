//GEMINI-pro DATASET v1.0 Category: Electronic Voting System ; Style: real-life
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

// Define the maximum number of candidates and voters
#define MAX_CANDIDATES 10
#define MAX_VOTERS 100

// Define the data structure for a candidate
typedef struct {
    char name[50];
    int votes;
} candidate_t;

// Define the data structure for a voter
typedef struct {
    char name[50];
    int voted;
} voter_t;

// Define the global variables
candidate_t candidates[MAX_CANDIDATES];
voter_t voters[MAX_VOTERS];
int num_candidates;
int num_voters;

// Function to initialize the election system
void init_election() {
    // Initialize the candidates
    num_candidates = 0;
    strcpy(candidates[0].name, "Alice");
    candidates[0].votes = 0;
    strcpy(candidates[1].name, "Bob");
    candidates[1].votes = 0;
    strcpy(candidates[2].name, "Carol");
    candidates[2].votes = 0;

    // Initialize the voters
    num_voters = 0;
    strcpy(voters[0].name, "John");
    voters[0].voted = 0;
    strcpy(voters[1].name, "Mary");
    voters[1].voted = 0;
    strcpy(voters[2].name, "Tom");
    voters[2].voted = 0;
}

// Function to print the election results
void print_results() {
    // Print the header
    printf("Election Results:\n");

    // Print the candidates and their votes
    for (int i = 0; i < num_candidates; i++) {
        printf("%s: %d votes\n", candidates[i].name, candidates[i].votes);
    }

    // Print the winner
    int max_votes = 0;
    int winner_index = -1;
    for (int i = 0; i < num_candidates; i++) {
        if (candidates[i].votes > max_votes) {
            max_votes = candidates[i].votes;
            winner_index = i;
        }
    }
    if (winner_index != -1) {
        printf("The winner is: %s\n", candidates[winner_index].name);
    } else {
        printf("There is no winner.\n");
    }
}

// Function to cast a vote
void cast_vote(int voter_index, int candidate_index) {
    // Check if the voter has already voted
    if (voters[voter_index].voted) {
        printf("Error: Voter %s has already voted.\n", voters[voter_index].name);
        return;
    }

    // Check if the candidate is valid
    if (candidate_index < 0 || candidate_index >= num_candidates) {
        printf("Error: Invalid candidate index %d.\n", candidate_index);
        return;
    }

    // Increment the candidate's vote count
    candidates[candidate_index].votes++;

    // Mark the voter as having voted
    voters[voter_index].voted = 1;
}

// Main function
int main() {
    // Initialize the election system
    init_election();

    // Cast some votes
    cast_vote(0, 0);
    cast_vote(1, 1);
    cast_vote(2, 2);

    // Print the election results
    print_results();

    return 0;
}