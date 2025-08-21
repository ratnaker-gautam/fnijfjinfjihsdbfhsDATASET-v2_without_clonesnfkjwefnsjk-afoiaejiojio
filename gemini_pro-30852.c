//GEMINI-pro DATASET v1.0 Category: Electronic Voting System ; Style: scientific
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
} candidate;

// Define the structure of a voter
typedef struct {
    char name[50];
    int has_voted;
} voter;

// Declare the array of candidates
candidate candidates[MAX_CANDIDATES];

// Declare the array of voters
voter voters[MAX_VOTERS];

// Declare the number of candidates and voters
int num_candidates;
int num_voters;

// Declare the winner of the election
candidate winner;

// Function to initialize the election system
void init_election() {
    // Set the number of candidates and voters to 0
    num_candidates = 0;
    num_voters = 0;

    // Initialize the candidates
    for (int i = 0; i < MAX_CANDIDATES; i++) {
        strcpy(candidates[i].name, "");
        candidates[i].votes = 0;
    }

    // Initialize the voters
    for (int i = 0; i < MAX_VOTERS; i++) {
        strcpy(voters[i].name, "");
        voters[i].has_voted = 0;
    }
}

// Function to add a candidate to the election
void add_candidate(char *name) {
    // Check if the number of candidates has reached the maximum
    if (num_candidates >= MAX_CANDIDATES) {
        printf("Error: The maximum number of candidates has been reached.\n");
        return;
    }

    // Copy the candidate's name to the array of candidates
    strcpy(candidates[num_candidates].name, name);

    // Increment the number of candidates
    num_candidates++;
}

// Function to add a voter to the election
void add_voter(char *name) {
    // Check if the number of voters has reached the maximum
    if (num_voters >= MAX_VOTERS) {
        printf("Error: The maximum number of voters has been reached.\n");
        return;
    }

    // Copy the voter's name to the array of voters
    strcpy(voters[num_voters].name, name);

    // Increment the number of voters
    num_voters++;
}

// Function to cast a vote for a candidate
void cast_vote(char *voter_name, char *candidate_name) {
    // Find the voter in the array of voters
    int voter_index = -1;
    for (int i = 0; i < num_voters; i++) {
        if (strcmp(voters[i].name, voter_name) == 0) {
            voter_index = i;
            break;
        }
    }

    // Check if the voter has already voted
    if (voter_index == -1 || voters[voter_index].has_voted) {
        printf("Error: The voter has already voted.\n");
        return;
    }

    // Find the candidate in the array of candidates
    int candidate_index = -1;
    for (int i = 0; i < num_candidates; i++) {
        if (strcmp(candidates[i].name, candidate_name) == 0) {
            candidate_index = i;
            break;
        }
    }

    // Check if the candidate is valid
    if (candidate_index == -1) {
        printf("Error: The candidate is not valid.\n");
        return;
    }

    // Increment the candidate's vote count
    candidates[candidate_index].votes++;

    // Mark the voter as having voted
    voters[voter_index].has_voted = 1;
}

// Function to find the winner of the election
void find_winner() {
    // Initialize the winner to the first candidate
    winner = candidates[0];

    // Iterate over the remaining candidates
    for (int i = 1; i < num_candidates; i++) {
        // If the current candidate has more votes than the winner, update the winner
        if (candidates[i].votes > winner.votes) {
            winner = candidates[i];
        }
    }
}

// Function to print the results of the election
void print_results() {
    // Print the winner of the election
    printf("The winner of the election is %s.\n", winner.name);

    // Print the number of votes for each candidate
    for (int i = 0; i < num_candidates; i++) {
        printf("%s: %d votes\n", candidates[i].name, candidates[i].votes);
    }
}

// Main function
int main() {
    // Initialize the election system
    init_election();

    // Add candidates to the election
    add_candidate("John Smith");
    add_candidate("Jane Doe");
    add_candidate("Bob Jones");

    // Add voters to the election
    add_voter("Alice");
    add_voter("Bob");
    add_voter("Carol");

    // Cast votes for the candidates
    cast_vote("Alice", "John Smith");
    cast_vote("Bob", "Jane Doe");
    cast_vote("Carol", "Bob Jones");

    // Find the winner of the election
    find_winner();

    // Print the results of the election
    print_results();

    return 0;
}