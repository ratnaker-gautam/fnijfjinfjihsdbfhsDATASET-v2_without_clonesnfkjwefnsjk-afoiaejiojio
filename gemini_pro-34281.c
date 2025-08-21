//GEMINI-pro DATASET v1.0 Category: Electronic Voting System ; Style: protected
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <time.h>

// Define the maximum number of candidates and voters
#define MAX_CANDIDATES 10
#define MAX_VOTERS 100

// Structure to store candidate information
typedef struct candidate {
    char name[50];
    int votes;
} candidate_t;

// Structure to store voter information
typedef struct voter {
    char name[50];
    int has_voted;
} voter_t;

// Array to store candidate information
candidate_t candidates[MAX_CANDIDATES];

// Array to store voter information
voter_t voters[MAX_VOTERS];

// Function to initialize the voting system
void initialize_voting_system() {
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

// Function to add a candidate to the voting system
void add_candidate(char *name) {
    // Find an empty slot in the candidates array
    int i = 0;
    while (i < MAX_CANDIDATES && strlen(candidates[i].name) != 0) {
        i++;
    }

    // If there is an empty slot, add the candidate to the array
    if (i < MAX_CANDIDATES) {
        strcpy(candidates[i].name, name);
        candidates[i].votes = 0;
    }
}

// Function to add a voter to the voting system
void add_voter(char *name) {
    // Find an empty slot in the voters array
    int i = 0;
    while (i < MAX_VOTERS && strlen(voters[i].name) != 0) {
        i++;
    }

    // If there is an empty slot, add the voter to the array
    if (i < MAX_VOTERS) {
        strcpy(voters[i].name, name);
        voters[i].has_voted = 0;
    }
}

// Function to cast a vote for a candidate
int cast_vote(char *voter_name, char *candidate_name) {
    // Find the voter in the voters array
    int voter_index = -1;
    for (int i = 0; i < MAX_VOTERS; i++) {
        if (strcmp(voters[i].name, voter_name) == 0) {
            voter_index = i;
            break;
        }
    }

    // If the voter was not found, return an error
    if (voter_index == -1) {
        return -1;
    }

    // Find the candidate in the candidates array
    int candidate_index = -1;
    for (int i = 0; i < MAX_CANDIDATES; i++) {
        if (strcmp(candidates[i].name, candidate_name) == 0) {
            candidate_index = i;
            break;
        }
    }

    // If the candidate was not found, return an error
    if (candidate_index == -1) {
        return -1;
    }

    // If the voter has already voted, return an error
    if (voters[voter_index].has_voted) {
        return -1;
    }

    // Cast the vote
    candidates[candidate_index].votes++;
    voters[voter_index].has_voted = 1;

    // Return a success code
    return 0;
}

// Function to get the results of the election
void get_results() {
    // Find the candidate with the most votes
    int max_votes = 0;
    int winner_index = -1;
    for (int i = 0; i < MAX_CANDIDATES; i++) {
        if (candidates[i].votes > max_votes) {
            max_votes = candidates[i].votes;
            winner_index = i;
        }
    }

    // Print the results
    printf("The winner of the election is %s with %d votes.\n", candidates[winner_index].name, candidates[winner_index].votes);
}

// Main function
int main() {
    // Initialize the voting system
    initialize_voting_system();

    // Add some candidates to the voting system
    add_candidate("John Smith");
    add_candidate("Jane Doe");
    add_candidate("Bob Jones");

    // Add some voters to the voting system
    add_voter("Alice");
    add_voter("Bob");
    add_voter("Carol");

    // Cast some votes
    cast_vote("Alice", "John Smith");
    cast_vote("Bob", "Jane Doe");
    cast_vote("Carol", "Bob Jones");

    // Get the results of the election
    get_results();

    return 0;
}