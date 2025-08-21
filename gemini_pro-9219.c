//GEMINI-pro DATASET v1.0 Category: Electronic Voting System ; Style: Dennis Ritchie
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <time.h>

// Define the maximum number of candidates and voters
#define MAX_CANDIDATES 10
#define MAX_VOTERS 100

// Define the data structure for a candidate
struct candidate {
    char name[50];
    int votes;
};

// Define the data structure for a voter
struct voter {
    char name[50];
    int has_voted;
};

// Define the global variables
struct candidate candidates[MAX_CANDIDATES];
struct voter voters[MAX_VOTERS];
int num_candidates;
int num_voters;

// Function to initialize the voting system
void init_voting_system() {
    // Initialize the candidates
    num_candidates = 0;
    for (int i = 0; i < MAX_CANDIDATES; i++) {
        candidates[i].name[0] = '\0';
        candidates[i].votes = 0;
    }

    // Initialize the voters
    num_voters = 0;
    for (int i = 0; i < MAX_VOTERS; i++) {
        voters[i].name[0] = '\0';
        voters[i].has_voted = 0;
    }
}

// Function to add a candidate to the voting system
void add_candidate(char *name) {
    if (num_candidates >= MAX_CANDIDATES) {
        printf("Error: Maximum number of candidates reached.\n");
        return;
    }

    strcpy(candidates[num_candidates].name, name);
    candidates[num_candidates].votes = 0;
    num_candidates++;
}

// Function to add a voter to the voting system
void add_voter(char *name) {
    if (num_voters >= MAX_VOTERS) {
        printf("Error: Maximum number of voters reached.\n");
        return;
    }

    strcpy(voters[num_voters].name, name);
    voters[num_voters].has_voted = 0;
    num_voters++;
}

// Function to cast a vote for a candidate
void cast_vote(char *voter_name, char *candidate_name) {
    // Find the voter
    int voter_index = -1;
    for (int i = 0; i < num_voters; i++) {
        if (strcmp(voters[i].name, voter_name) == 0) {
            voter_index = i;
            break;
        }
    }

    // Check if the voter has already voted
    if (voter_index == -1 || voters[voter_index].has_voted) {
        printf("Error: Voter has already voted or does not exist.\n");
        return;
    }

    // Find the candidate
    int candidate_index = -1;
    for (int i = 0; i < num_candidates; i++) {
        if (strcmp(candidates[i].name, candidate_name) == 0) {
            candidate_index = i;
            break;
        }
    }

    // Check if the candidate exists
    if (candidate_index == -1) {
        printf("Error: Candidate does not exist.\n");
        return;
    }

    // Cast the vote
    candidates[candidate_index].votes++;
    voters[voter_index].has_voted = 1;
}

// Function to print the results of the election
void print_results() {
    // Find the winner
    int winner_index = -1;
    int max_votes = -1;
    for (int i = 0; i < num_candidates; i++) {
        if (candidates[i].votes > max_votes) {
            winner_index = i;
            max_votes = candidates[i].votes;
        }
    }

    // Print the results
    printf("Election Results:\n");
    for (int i = 0; i < num_candidates; i++) {
        printf("%s: %d votes\n", candidates[i].name, candidates[i].votes);
    }
    printf("Winner: %s\n", candidates[winner_index].name);
}

// Main function
int main() {
    // Initialize the voting system
    init_voting_system();

    // Add some candidates
    add_candidate("Alice");
    add_candidate("Bob");
    add_candidate("Charlie");

    // Add some voters
    add_voter("John");
    add_voter("Mary");
    add_voter("Tom");

    // Cast some votes
    cast_vote("John", "Alice");
    cast_vote("Mary", "Bob");
    cast_vote("Tom", "Charlie");

    // Print the results of the election
    print_results();

    return 0;
}