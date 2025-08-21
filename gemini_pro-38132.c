//GEMINI-pro DATASET v1.0 Category: Electronic Voting System ; Style: high level of detail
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
    char name[50];
    int voted;
} Voter;

// Define the array of candidates
Candidate candidates[MAX_CANDIDATES];

// Define the array of voters
Voter voters[MAX_VOTERS];

// Define the number of candidates
int num_candidates;

// Define the number of voters
int num_voters;

// Initialize the voting system
void init_voting_system() {
    // Set the number of candidates to 0
    num_candidates = 0;

    // Set the number of voters to 0
    num_voters = 0;
}

// Add a candidate to the voting system
void add_candidate(char *name) {
    // Check if the maximum number of candidates has been reached
    if (num_candidates == MAX_CANDIDATES) {
        printf("Error: Maximum number of candidates reached.\n");
        return;
    }

    // Copy the candidate's name to the array of candidates
    strcpy(candidates[num_candidates].name, name);

    // Set the candidate's votes to 0
    candidates[num_candidates].votes = 0;

    // Increment the number of candidates
    num_candidates++;
}

// Add a voter to the voting system
void add_voter(char *name) {
    // Check if the maximum number of voters has been reached
    if (num_voters == MAX_VOTERS) {
        printf("Error: Maximum number of voters reached.\n");
        return;
    }

    // Copy the voter's name to the array of voters
    strcpy(voters[num_voters].name, name);

    // Set the voter's voted flag to 0
    voters[num_voters].voted = 0;

    // Increment the number of voters
    num_voters++;
}

// Vote for a candidate
void vote(char *name, char *candidate) {
    // Find the voter in the array of voters
    int voter_index = -1;
    for (int i = 0; i < num_voters; i++) {
        if (strcmp(voters[i].name, name) == 0) {
            voter_index = i;
            break;
        }
    }

    // Check if the voter has already voted
    if (voters[voter_index].voted == 1) {
        printf("Error: Voter has already voted.\n");
        return;
    }

    // Find the candidate in the array of candidates
    int candidate_index = -1;
    for (int i = 0; i < num_candidates; i++) {
        if (strcmp(candidates[i].name, candidate) == 0) {
            candidate_index = i;
            break;
        }
    }

    // Check if the candidate is valid
    if (candidate_index == -1) {
        printf("Error: Invalid candidate.\n");
        return;
    }

    // Increment the candidate's votes
    candidates[candidate_index].votes++;

    // Set the voter's voted flag to 1
    voters[voter_index].voted = 1;
}

// Print the results of the election
void print_results() {
    // Print the header
    printf("Election Results:\n");

    // Print the candidates and their votes
    for (int i = 0; i < num_candidates; i++) {
        printf("%s: %d votes\n", candidates[i].name, candidates[i].votes);
    }

    // Print the winner
    int winning_votes = 0;
    char *winning_candidate = NULL;
    for (int i = 0; i < num_candidates; i++) {
        if (candidates[i].votes > winning_votes) {
            winning_votes = candidates[i].votes;
            winning_candidate = candidates[i].name;
        }
    }

    printf("Winner: %s\n", winning_candidate);
}

// Main function
int main() {
    // Initialize the voting system
    init_voting_system();

    // Add candidates to the voting system
    add_candidate("John Doe");
    add_candidate("Jane Doe");
    add_candidate("Bill Smith");

    // Add voters to the voting system
    add_voter("Alice");
    add_voter("Bob");
    add_voter("Carol");

    // Vote for candidates
    vote("Alice", "John Doe");
    vote("Bob", "Jane Doe");
    vote("Carol", "Bill Smith");

    // Print the results of the election
    print_results();

    return 0;
}