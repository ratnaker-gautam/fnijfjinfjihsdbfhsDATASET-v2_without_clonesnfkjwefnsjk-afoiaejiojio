//GEMINI-pro DATASET v1.0 Category: Electronic Voting System ; Style: unmistakable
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

// Declare the array of candidates
candidate_t candidates[MAX_CANDIDATES];

// Declare the array of voters
voter_t voters[MAX_VOTERS];

// Declare the number of candidates and voters
int num_candidates;
int num_voters;

// Function to print the welcome message
void print_welcome_message() {
    printf("Welcome to the Electronic Voting System!\n");
    printf("Please follow the instructions carefully.\n");
}

// Function to register a candidate
void register_candidate(char *name) {
    // Check if the number of candidates has reached the maximum
    if (num_candidates >= MAX_CANDIDATES) {
        printf("Error: The maximum number of candidates has been reached.\n");
        return;
    }

    // Copy the candidate's name to the array of candidates
    strcpy(candidates[num_candidates].name, name);

    // Initialize the candidate's vote count to 0
    candidates[num_candidates].votes = 0;

    // Increment the number of candidates
    num_candidates++;
}

// Function to register a voter
void register_voter(char *name) {
    // Check if the number of voters has reached the maximum
    if (num_voters >= MAX_VOTERS) {
        printf("Error: The maximum number of voters has been reached.\n");
        return;
    }

    // Copy the voter's name to the array of voters
    strcpy(voters[num_voters].name, name);

    // Initialize the voter's voted flag to 0
    voters[num_voters].voted = 0;

    // Increment the number of voters
    num_voters++;
}

// Function to cast a vote
void cast_vote(char *name, int candidate_id) {
    // Check if the voter has already voted
    for (int i = 0; i < num_voters; i++) {
        if (strcmp(voters[i].name, name) == 0 && voters[i].voted == 1) {
            printf("Error: This voter has already voted.\n");
            return;
        }
    }

    // Check if the candidate ID is valid
    if (candidate_id < 0 || candidate_id >= num_candidates) {
        printf("Error: Invalid candidate ID.\n");
        return;
    }

    // Increment the vote count for the selected candidate
    candidates[candidate_id].votes++;

    // Update the voter's voted flag to 1
    for (int i = 0; i < num_voters; i++) {
        if (strcmp(voters[i].name, name) == 0) {
            voters[i].voted = 1;
            break;
        }
    }
}

// Function to print the results of the election
void print_results() {
    // Find the candidate with the most votes
    int max_votes = 0;
    int winner_id = -1;
    for (int i = 0; i < num_candidates; i++) {
        if (candidates[i].votes > max_votes) {
            max_votes = candidates[i].votes;
            winner_id = i;
        }
    }

    // Print the name of the winning candidate
    printf("The winner of the election is: %s\n", candidates[winner_id].name);
}

// Main function
int main() {
    // Print the welcome message
    print_welcome_message();

    // Register the candidates
    register_candidate("John Doe");
    register_candidate("Jane Doe");
    register_candidate("Bob Smith");

    // Register the voters
    register_voter("Alice Johnson");
    register_voter("Bob Johnson");
    register_voter("Carol Johnson");

    // Cast the votes
    cast_vote("Alice Johnson", 0);
    cast_vote("Bob Johnson", 1);
    cast_vote("Carol Johnson", 2);

    // Print the results of the election
    print_results();

    return 0;
}