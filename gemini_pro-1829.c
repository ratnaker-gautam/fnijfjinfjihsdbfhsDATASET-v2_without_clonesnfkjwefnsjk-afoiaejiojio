//GEMINI-pro DATASET v1.0 Category: Electronic Voting System ; Style: relaxed
#include <stdio.h>
#include <stdlib.h>

// Define the maximum number of candidates and voters
#define MAX_CANDIDATES 10
#define MAX_VOTERS 100

// Define the data structures for candidates and voters
typedef struct {
    char name[50];
    int votes;
} Candidate;

typedef struct {
    char name[50];
    int voted;
} Voter;

// Define the global variables
Candidate candidates[MAX_CANDIDATES];
Voter voters[MAX_VOTERS];
int num_candidates, num_voters;

// Function to initialize the election system
void initialize_election() {
    // Initialize the candidates
    num_candidates = 0;

    // Initialize the voters
    num_voters = 0;
}

// Function to add a candidate to the election
void add_candidate(char *name) {
    // Check if the number of candidates has reached the maximum
    if (num_candidates == MAX_CANDIDATES) {
        printf("Error: Maximum number of candidates reached.\n");
        return;
    }

    // Copy the candidate's name
    strcpy(candidates[num_candidates].name, name);

    // Initialize the candidate's votes to 0
    candidates[num_candidates].votes = 0;

    // Increment the number of candidates
    num_candidates++;
}

// Function to add a voter to the election
void add_voter(char *name) {
    // Check if the number of voters has reached the maximum
    if (num_voters == MAX_VOTERS) {
        printf("Error: Maximum number of voters reached.\n");
        return;
    }

    // Copy the voter's name
    strcpy(voters[num_voters].name, name);

    // Initialize the voter's voted flag to 0
    voters[num_voters].voted = 0;

    // Increment the number of voters
    num_voters++;
}

// Function to cast a vote
void cast_vote(char *voter_name, char *candidate_name) {
    // Find the voter's index
    int voter_index;
    for (voter_index = 0; voter_index < num_voters; voter_index++) {
        if (strcmp(voters[voter_index].name, voter_name) == 0) {
            break;
        }
    }

    // Check if the voter has already voted
    if (voters[voter_index].voted == 1) {
        printf("Error: Voter has already voted.\n");
        return;
    }

    // Find the candidate's index
    int candidate_index;
    for (candidate_index = 0; candidate_index < num_candidates; candidate_index++) {
        if (strcmp(candidates[candidate_index].name, candidate_name) == 0) {
            break;
        }
    }

    // Increment the candidate's votes
    candidates[candidate_index].votes++;

    // Set the voter's voted flag to 1
    voters[voter_index].voted = 1;
}

// Function to get the winner of the election
char *get_winner() {
    // Find the candidate with the most votes
    int max_votes = 0;
    int winner_index;
    for (int i = 0; i < num_candidates; i++) {
        if (candidates[i].votes > max_votes) {
            max_votes = candidates[i].votes;
            winner_index = i;
        }
    }

    // Return the winner's name
    return candidates[winner_index].name;
}

// Function to print the results of the election
void print_results() {
    // Print the winner of the election
    printf("The winner of the election is: %s\n", get_winner());

    // Print the votes for each candidate
    for (int i = 0; i < num_candidates; i++) {
        printf("%s: %d votes\n", candidates[i].name, candidates[i].votes);
    }
}

// Main function
int main() {
    // Initialize the election system
    initialize_election();

    // Add candidates to the election
    add_candidate("Alice");
    add_candidate("Bob");
    add_candidate("Carol");

    // Add voters to the election
    add_voter("John");
    add_voter("Mary");
    add_voter("Tom");

    // Cast votes
    cast_vote("John", "Alice");
    cast_vote("Mary", "Bob");
    cast_vote("Tom", "Carol");

    // Print the results of the election
    print_results();

    return 0;
}