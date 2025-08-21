//GEMINI-pro DATASET v1.0 Category: Electronic Voting System ; Style: scalable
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
    int has_voted;
} Voter;

// Create an array of candidates
Candidate candidates[MAX_CANDIDATES];

// Create an array of voters
Voter voters[MAX_VOTERS];

// Initialize the system
void init_system() {
    // Initialize the candidates
    for (int i = 0; i < MAX_CANDIDATES; i++) {
        strcpy(candidates[i].name, "");
        candidates[i].votes = 0;
    }

    // Initialize the voters
    for (int i = 0; i < MAX_VOTERS; i++) {
        voters[i].id = i;
        voters[i].has_voted = 0;
    }
}

// Add a candidate to the system
void add_candidate(char *name) {
    // Find an empty slot in the candidates array
    int i;
    for (i = 0; i < MAX_CANDIDATES; i++) {
        if (strcmp(candidates[i].name, "") == 0) {
            break;
        }
    }

    // If no empty slot is found, return an error
    if (i == MAX_CANDIDATES) {
        printf("Error: Maximum number of candidates reached.\n");
        return;
    }

    // Copy the candidate's name into the array
    strcpy(candidates[i].name, name);
}

// Add a voter to the system
void add_voter(int id) {
    // Find an empty slot in the voters array
    int i;
    for (i = 0; i < MAX_VOTERS; i++) {
        if (voters[i].id == -1) {
            break;
        }
    }

    // If no empty slot is found, return an error
    if (i == MAX_VOTERS) {
        printf("Error: Maximum number of voters reached.\n");
        return;
    }

    // Set the voter's ID
    voters[i].id = id;
}

// Cast a vote for a candidate
void cast_vote(int voter_id, char *candidate_name) {
    // Find the voter by their ID
    int voter_index;
    for (voter_index = 0; voter_index < MAX_VOTERS; voter_index++) {
        if (voters[voter_index].id == voter_id) {
            break;
        }
    }

    // If the voter is not found, return an error
    if (voter_index == MAX_VOTERS) {
        printf("Error: Voter not found.\n");
        return;
    }

    // Find the candidate by their name
    int candidate_index;
    for (candidate_index = 0; candidate_index < MAX_CANDIDATES; candidate_index++) {
        if (strcmp(candidates[candidate_index].name, candidate_name) == 0) {
            break;
        }
    }

    // If the candidate is not found, return an error
    if (candidate_index == MAX_CANDIDATES) {
        printf("Error: Candidate not found.\n");
        return;
    }

    // Check if the voter has already voted
    if (voters[voter_index].has_voted) {
        printf("Error: Voter has already voted.\n");
        return;
    }

    // Increment the candidate's vote count
    candidates[candidate_index].votes++;

    // Mark the voter as having voted
    voters[voter_index].has_voted = 1;
}

// Get the results of the election
void get_results() {
    // Find the candidate with the most votes
    int winning_candidate_index;
    int max_votes = 0;
    for (int i = 0; i < MAX_CANDIDATES; i++) {
        if (candidates[i].votes > max_votes) {
            max_votes = candidates[i].votes;
            winning_candidate_index = i;
        }
    }

    // Print the name of the winning candidate
    printf("The winner is: %s\n", candidates[winning_candidate_index].name);
}

// Main function
int main() {
    // Initialize the system
    init_system();

    // Add some candidates to the system
    add_candidate("Alice");
    add_candidate("Bob");
    add_candidate("Charlie");

    // Add some voters to the system
    add_voter(1);
    add_voter(2);
    add_voter(3);

    // Cast some votes
    cast_vote(1, "Alice");
    cast_vote(2, "Bob");
    cast_vote(3, "Charlie");

    // Get the results of the election
    get_results();

    return 0;
}