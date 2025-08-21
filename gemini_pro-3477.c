//GEMINI-pro DATASET v1.0 Category: Electronic Voting System ; Style: single-threaded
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
} candidate_t;

// Define the structure of a voter
typedef struct {
    int id;
    int has_voted;
} voter_t;

// Define the array of candidates
candidate_t candidates[MAX_CANDIDATES];

// Define the array of voters
voter_t voters[MAX_VOTERS];

// Define the current number of candidates and voters
int num_candidates = 0;
int num_voters = 0;

// Function to add a candidate
void add_candidate(char *name) {
    // Check if the array of candidates is full
    if (num_candidates >= MAX_CANDIDATES) {
        printf("Error: The array of candidates is full.\n");
        return;
    }

    // Copy the name of the candidate into the array
    strcpy(candidates[num_candidates].name, name);

    // Initialize the number of votes for the candidate to 0
    candidates[num_candidates].votes = 0;

    // Increment the number of candidates
    num_candidates++;
}

// Function to add a voter
void add_voter(int id) {
    // Check if the array of voters is full
    if (num_voters >= MAX_VOTERS) {
        printf("Error: The array of voters is full.\n");
        return;
    }

    // Copy the id of the voter into the array
    voters[num_voters].id = id;

    // Initialize the has_voted flag for the voter to 0
    voters[num_voters].has_voted = 0;

    // Increment the number of voters
    num_voters++;
}

// Function to vote for a candidate
void vote(int voter_id, int candidate_index) {
    // Check if the voter has already voted
    if (voters[voter_id].has_voted) {
        printf("Error: Voter has already voted.\n");
        return;
    }

    // Check if the candidate index is valid
    if (candidate_index < 0 || candidate_index >= num_candidates) {
        printf("Error: Invalid candidate index.\n");
        return;
    }

    // Increment the number of votes for the candidate
    candidates[candidate_index].votes++;

    // Set the has_voted flag for the voter to 1
    voters[voter_id].has_voted = 1;
}

// Function to print the results of the election
void print_results() {
    // Print the header
    printf("Election Results:\n");

    // Print the name and number of votes for each candidate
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

    printf("Winner: %s\n", candidates[winner_index].name);
}

// Main function
int main() {
    // Add some candidates
    add_candidate("Alice");
    add_candidate("Bob");
    add_candidate("Carol");

    // Add some voters
    add_voter(1);
    add_voter(2);
    add_voter(3);

    // Vote for some candidates
    vote(1, 0);
    vote(2, 1);
    vote(3, 2);

    // Print the results of the election
    print_results();

    return 0;
}