//GEMINI-pro DATASET v1.0 Category: Electronic Voting System ; Style: complete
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
    char name[50];
    int voted;
} voter_t;

// Define the array of candidates
candidate_t candidates[MAX_CANDIDATES];

// Define the array of voters
voter_t voters[MAX_VOTERS];

// Define the number of candidates and voters
int num_candidates;
int num_voters;

// Initialize the voting system
void init_voting_system() {
    // Initialize the candidates
    num_candidates = 0;

    // Initialize the voters
    num_voters = 0;
}

// Add a candidate to the voting system
void add_candidate(char *name) {
    // Check if the number of candidates has reached the maximum
    if (num_candidates >= MAX_CANDIDATES) {
        printf("Error: The maximum number of candidates has been reached.\n");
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
    if (num_voters >= MAX_VOTERS) {
        printf("Error: The maximum number of voters has been reached.\n");
        return;
    }

    // Add the voter to the array of voters
    strcpy(voters[num_voters].name, name);
    voters[num_voters].voted = 0;

    // Increment the number of voters
    num_voters++;
}

// Vote for a candidate
void vote(char *voter_name, char *candidate_name) {
    // Find the voter
    int voter_index = -1;
    for (int i = 0; i < num_voters; i++) {
        if (strcmp(voters[i].name, voter_name) == 0) {
            voter_index = i;
            break;
        }
    }

    // Check if the voter has already voted
    if (voter_index == -1 || voters[voter_index].voted) {
        printf("Error: The voter has already voted.\n");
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

    // Check if the candidate is valid
    if (candidate_index == -1) {
        printf("Error: The candidate is not valid.\n");
        return;
    }

    // Increment the candidate's vote count
    candidates[candidate_index].votes++;

    // Mark the voter as having voted
    voters[voter_index].voted = 1;
}

// Get the winner of the election
char *get_winner() {
    // Find the candidate with the most votes
    int max_votes = 0;
    char *winner = NULL;
    for (int i = 0; i < num_candidates; i++) {
        if (candidates[i].votes > max_votes) {
            max_votes = candidates[i].votes;
            winner = candidates[i].name;
        }
    }

    return winner;
}

// Print the results of the election
void print_results() {
    // Print the winner
    char *winner = get_winner();
    printf("The winner of the election is %s.\n", winner);

    // Print the votes for each candidate
    for (int i = 0; i < num_candidates; i++) {
        printf("%s: %d votes\n", candidates[i].name, candidates[i].votes);
    }
}

// Main function
int main() {
    // Initialize the voting system
    init_voting_system();

    // Add candidates to the voting system
    add_candidate("Alice");
    add_candidate("Bob");
    add_candidate("Charlie");

    // Add voters to the voting system
    add_voter("John");
    add_voter("Mary");
    add_voter("Tom");

    // Vote for candidates
    vote("John", "Alice");
    vote("Mary", "Bob");
    vote("Tom", "Charlie");

    // Print the results of the election
    print_results();

    return 0;
}