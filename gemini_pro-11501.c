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

// Initialize the system
void init() {
    // Initialize the candidates
    for (int i = 0; i < MAX_CANDIDATES; i++) {
        strcpy(candidates[i].name, "");
        candidates[i].votes = 0;
    }

    // Initialize the voters
    for (int i = 0; i < MAX_VOTERS; i++) {
        strcpy(voters[i].name, "");
        voters[i].voted = 0;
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

    // If there is no empty slot, return an error
    if (i == MAX_CANDIDATES) {
        printf("Error: Cannot add candidate, maximum number of candidates reached.\n");
        return;
    }

    // Add the candidate to the array
    strcpy(candidates[i].name, name);
}

// Add a voter to the system
void add_voter(char *name) {
    // Find an empty slot in the voters array
    int i;
    for (i = 0; i < MAX_VOTERS; i++) {
        if (strcmp(voters[i].name, "") == 0) {
            break;
        }
    }

    // If there is no empty slot, return an error
    if (i == MAX_VOTERS) {
        printf("Error: Cannot add voter, maximum number of voters reached.\n");
        return;
    }

    // Add the voter to the array
    strcpy(voters[i].name, name);
}

// Vote for a candidate
void vote(char *voter_name, char *candidate_name) {
    // Find the voter in the voters array
    int voter_index;
    for (voter_index = 0; voter_index < MAX_VOTERS; voter_index++) {
        if (strcmp(voters[voter_index].name, voter_name) == 0) {
            break;
        }
    }

    // If the voter is not found, return an error
    if (voter_index == MAX_VOTERS) {
        printf("Error: Voter not found.\n");
        return;
    }

    // Find the candidate in the candidates array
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

    // Increment the vote count for the candidate
    candidates[candidate_index].votes++;

    // Mark the voter as having voted
    voters[voter_index].voted = 1;
}

// Print the results of the election
void print_results() {
    // Find the winner of the election
    int winner_index;
    int max_votes = 0;
    for (int i = 0; i < MAX_CANDIDATES; i++) {
        if (candidates[i].votes > max_votes) {
            winner_index = i;
            max_votes = candidates[i].votes;
        }
    }

    // Print the winner's name
    printf("The winner of the election is: %s\n", candidates[winner_index].name);

    // Print the vote count for each candidate
    for (int i = 0; i < MAX_CANDIDATES; i++) {
        printf("%s: %d votes\n", candidates[i].name, candidates[i].votes);
    }
}

// Main function
int main() {
    // Initialize the system
    init();

    // Add some candidates to the system
    add_candidate("John Smith");
    add_candidate("Jane Doe");
    add_candidate("Bob Jones");

    // Add some voters to the system
    add_voter("Alice");
    add_voter("Bob");
    add_voter("Carol");

    // Simulate some votes
    vote("Alice", "John Smith");
    vote("Bob", "Jane Doe");
    vote("Carol", "Bob Jones");

    // Print the results of the election
    print_results();

    return 0;
}