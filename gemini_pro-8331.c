//GEMINI-pro DATASET v1.0 Category: Electronic Voting System ; Style: automated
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

// Declare the array of candidates and voters
Candidate candidates[MAX_CANDIDATES];
Voter voters[MAX_VOTERS];

// Declare the number of candidates and voters
int num_candidates;
int num_voters;

// Declare the winner of the election
Candidate winner;

// Function to initialize the election
void initialize_election() {
    // Set the number of candidates and voters to 0
    num_candidates = 0;
    num_voters = 0;

    // Initialize the winner to the first candidate
    winner = candidates[0];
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

    // Set the candidate's votes to 0
    candidates[num_candidates].votes = 0;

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

    // Set the voter's voted flag to 0
    voters[num_voters].voted = 0;

    // Increment the number of voters
    num_voters++;
}

// Function to vote for a candidate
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
    if (voters[voter_index].voted) {
        printf("Error: The voter has already voted.\n");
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
        printf("Error: The candidate is not valid.\n");
        return;
    }

    // Increment the candidate's votes
    candidates[candidate_index].votes++;

    // Set the voter's voted flag to 1
    voters[voter_index].voted = 1;
}

// Function to get the winner of the election
Candidate get_winner() {
    // Find the candidate with the most votes
    Candidate winner = candidates[0];
    for (int i = 1; i < num_candidates; i++) {
        if (candidates[i].votes > winner.votes) {
            winner = candidates[i];
        }
    }

    return winner;
}

// Function to print the results of the election
void print_results() {
    // Print the name of the winner
    printf("The winner of the election is %s.\n", winner.name);

    // Print the number of votes for each candidate
    for (int i = 0; i < num_candidates; i++) {
        printf("%s: %d votes\n", candidates[i].name, candidates[i].votes);
    }
}

// Main function
int main() {
    // Initialize the election
    initialize_election();

    // Add some candidates to the election
    add_candidate("John Doe");
    add_candidate("Jane Doe");
    add_candidate("Bob Smith");

    // Add some voters to the election
    add_voter("Alice");
    add_voter("Bob");
    add_voter("Carol");

    // Vote for some candidates
    vote("Alice", "John Doe");
    vote("Bob", "Jane Doe");
    vote("Carol", "Bob Smith");

    // Get the winner of the election
    winner = get_winner();

    // Print the results of the election
    print_results();

    return 0;
}