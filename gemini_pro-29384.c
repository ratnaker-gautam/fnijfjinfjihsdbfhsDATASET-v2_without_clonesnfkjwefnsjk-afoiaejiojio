//GEMINI-pro DATASET v1.0 Category: Electronic Voting System ; Style: beginner-friendly
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

// Define the maximum number of candidates and voters
#define MAX_CANDIDATES 10
#define MAX_VOTERS 100

// Declare the candidate struct
typedef struct candidate {
    char name[50];
    int votes;
} candidate_t;

// Declare the voter struct
typedef struct voter {
    char name[50];
    int has_voted;
} voter_t;

// Declare the array of candidates
candidate_t candidates[MAX_CANDIDATES];

// Declare the array of voters
voter_t voters[MAX_VOTERS];

// Declare the number of candidates
int num_candidates;

// Declare the number of voters
int num_voters;

// Initialize the electronic voting system
void initialize_voting_system() {
    // Initialize the number of candidates and voters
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

// Add a candidate to the voting system
void add_candidate(char *name) {
    // Check if the number of candidates has reached the maximum
    if (num_candidates == MAX_CANDIDATES) {
        printf("Error: Maximum number of candidates reached\n");
        return;
    }

    // Add the candidate to the array of candidates
    strcpy(candidates[num_candidates].name, name);
    candidates[num_candidates].votes = 0;

    // Increment the number of candidates
    num_candidates++;
}

// Add a voter to the voting system
void add_voter(char *name) {
    // Check if the number of voters has reached the maximum
    if (num_voters == MAX_VOTERS) {
        printf("Error: Maximum number of voters reached\n");
        return;
    }

    // Add the voter to the array of voters
    strcpy(voters[num_voters].name, name);
    voters[num_voters].has_voted = 0;

    // Increment the number of voters
    num_voters++;
}

// Cast a vote for a candidate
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
    if (voters[voter_index].has_voted == 1) {
        printf("Error: Voter has already voted\n");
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
        printf("Error: Invalid candidate\n");
        return;
    }

    // Cast the vote for the candidate
    candidates[candidate_index].votes++;

    // Mark the voter as having voted
    voters[voter_index].has_voted = 1;
}

// Print the results of the election
void print_results() {
    // Find the winner of the election
    int winner_index = -1;
    int max_votes = -1;
    for (int i = 0; i < num_candidates; i++) {
        if (candidates[i].votes > max_votes) {
            winner_index = i;
            max_votes = candidates[i].votes;
        }
    }

    // Print the name of the winner
    printf("The winner of the election is: %s\n", candidates[winner_index].name);

    // Print the number of votes for each candidate
    printf("Votes for each candidate:\n");
    for (int i = 0; i < num_candidates; i++) {
        printf("%s: %d votes\n", candidates[i].name, candidates[i].votes);
    }
}

// Main function
int main() {
    // Initialize the electronic voting system
    initialize_voting_system();

    // Add some candidates to the voting system
    add_candidate("John Doe");
    add_candidate("Jane Doe");
    add_candidate("Bob Smith");

    // Add some voters to the voting system
    add_voter("Alice");
    add_voter("Bob");
    add_voter("Carol");

    // Cast some votes
    cast_vote("Alice", "John Doe");
    cast_vote("Bob", "Jane Doe");
    cast_vote("Carol", "Bob Smith");

    // Print the results of the election
    print_results();

    return 0;
}