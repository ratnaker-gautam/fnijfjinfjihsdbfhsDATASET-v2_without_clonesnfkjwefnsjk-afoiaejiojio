//GEMINI-pro DATASET v1.0 Category: Electronic Voting System ; Style: multiplayer
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>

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
    char name[50];
    int voted;
} voter_t;

// Define the array of candidates
candidate_t candidates[MAX_CANDIDATES];

// Define the array of voters
voter_t voters[MAX_VOTERS];

// Initialize the number of candidates and voters
int num_candidates = 0;
int num_voters = 0;

// Initialize the votes for each candidate
int votes[MAX_CANDIDATES];

// Function to add a candidate
void add_candidate(char *name) {
    strcpy(candidates[num_candidates].name, name);
    candidates[num_candidates].votes = 0;
    num_candidates++;
}

// Function to add a voter
void add_voter(char *name) {
    strcpy(voters[num_voters].name, name);
    voters[num_voters].voted = 0;
    num_voters++;
}

// Function to vote for a candidate
void vote(int voter_index, int candidate_index) {
    if (voters[voter_index].voted) {
        printf("Error: Voter has already voted\n");
        return;
    }

    candidates[candidate_index].votes++;
    voters[voter_index].voted = 1;
}

// Function to print the results of the election
void print_results() {
    printf("Election results:\n");
    for (int i = 0; i < num_candidates; i++) {
        printf("%s: %d votes\n", candidates[i].name, candidates[i].votes);
    }
}

// Main function
int main() {
    // Add some candidates
    add_candidate("John Doe");
    add_candidate("Jane Doe");
    add_candidate("Bob Smith");

    // Add some voters
    add_voter("Alice");
    add_voter("Bob");
    add_voter("Carol");

    // Simulate the voting process
    vote(0, 0);
    vote(1, 1);
    vote(2, 2);

    // Print the results of the election
    print_results();

    return 0;
}