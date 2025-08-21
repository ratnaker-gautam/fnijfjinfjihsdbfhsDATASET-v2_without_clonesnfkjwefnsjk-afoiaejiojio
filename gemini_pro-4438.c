//GEMINI-pro DATASET v1.0 Category: Electronic Voting System ; Style: satisfied
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

// Define the maximum number of candidates
#define MAX_CANDIDATES 10

// Define the maximum number of voters
#define MAX_VOTERS 100

// Define the structure of a candidate
typedef struct {
    char name[50];
    int votes;
} candidate_t;

// Define the structure of a voter
typedef struct {
    char name[50];
    int has_voted;
} voter_t;

// Define the array of candidates
candidate_t candidates[MAX_CANDIDATES];

// Define the array of voters
voter_t voters[MAX_VOTERS];

// Define the number of candidates
int num_candidates = 0;

// Define the number of voters
int num_voters = 0;

// Define the current voter
int current_voter = 0;

// Define the winner
int winner = -1;

// Function to add a candidate
void add_candidate(char *name) {
    strcpy(candidates[num_candidates].name, name);
    candidates[num_candidates].votes = 0;
    num_candidates++;
}

// Function to add a voter
void add_voter(char *name) {
    strcpy(voters[num_voters].name, name);
    voters[num_voters].has_voted = 0;
    num_voters++;
}

// Function to vote for a candidate
void vote(int candidate_index) {
    if (voters[current_voter].has_voted) {
        printf("Error: Voter has already voted.\n");
    } else {
        candidates[candidate_index].votes++;
        voters[current_voter].has_voted = 1;
    }
}

// Function to find the winner
void find_winner() {
    int max_votes = 0;
    for (int i = 0; i < num_candidates; i++) {
        if (candidates[i].votes > max_votes) {
            max_votes = candidates[i].votes;
            winner = i;
        }
    }
}

// Function to print the results
void print_results() {
    printf("Election Results:\n");
    for (int i = 0; i < num_candidates; i++) {
        printf("%s: %d votes\n", candidates[i].name, candidates[i].votes);
    }
    printf("Winner: %s\n", candidates[winner].name);
}

// Main function
int main() {
    // Add candidates
    add_candidate("Alice");
    add_candidate("Bob");
    add_candidate("Charlie");

    // Add voters
    add_voter("John");
    add_voter("Mary");
    add_voter("Tom");

    // Cast votes
    vote(0);
    vote(1);
    vote(2);

    // Find the winner
    find_winner();

    // Print the results
    print_results();

    return 0;
}