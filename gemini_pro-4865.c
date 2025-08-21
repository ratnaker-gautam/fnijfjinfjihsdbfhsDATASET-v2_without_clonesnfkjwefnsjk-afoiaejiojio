//GEMINI-pro DATASET v1.0 Category: Electronic Voting System ; Style: energetic
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_CANDIDATES 10
#define MAX_VOTERS 100

// Structure to represent a candidate
struct candidate {
    int id;
    char name[50];
    int votes;
};

// Structure to represent a voter
struct voter {
    int id;
    int candidate_id;
};

// Array of candidates
struct candidate candidates[MAX_CANDIDATES];

// Array of voters
struct voter voters[MAX_VOTERS];

// Number of candidates
int num_candidates;

// Number of voters
int num_voters;

// Function to initialize the election system
void init_election_system() {
    // Set the number of candidates to 0
    num_candidates = 0;

    // Set the number of voters to 0
    num_voters = 0;
}

// Function to add a candidate to the election system
void add_candidate(int id, char *name) {
    // Check if the maximum number of candidates has been reached
    if (num_candidates >= MAX_CANDIDATES) {
        printf("Error: Maximum number of candidates has been reached.\n");
        return;
    }

    // Add the candidate to the array of candidates
    candidates[num_candidates].id = id;
    strcpy(candidates[num_candidates].name, name);
    candidates[num_candidates].votes = 0;

    // Increment the number of candidates
    num_candidates++;
}

// Function to add a voter to the election system
void add_voter(int id, int candidate_id) {
    // Check if the maximum number of voters has been reached
    if (num_voters >= MAX_VOTERS) {
        printf("Error: Maximum number of voters has been reached.\n");
        return;
    }

    // Add the voter to the array of voters
    voters[num_voters].id = id;
    voters[num_voters].candidate_id = candidate_id;

    // Increment the number of voters
    num_voters++;
}

// Function to cast a vote for a candidate
void cast_vote(int voter_id, int candidate_id) {
    // Check if the voter is registered to vote
    int i;
    for (i = 0; i < num_voters; i++) {
        if (voters[i].id == voter_id) {
            break;
        }
    }

    // If the voter is not registered to vote, return an error
    if (i == num_voters) {
        printf("Error: Voter is not registered to vote.\n");
        return;
    }

    // Check if the candidate is valid
    int j;
    for (j = 0; j < num_candidates; j++) {
        if (candidates[j].id == candidate_id) {
            break;
        }
    }

    // If the candidate is not valid, return an error
    if (j == num_candidates) {
        printf("Error: Candidate is not valid.\n");
        return;
    }

    // Increment the number of votes for the candidate
    candidates[j].votes++;
}

// Function to get the winner of the election
int get_winner() {
    // Find the candidate with the most votes
    int i;
    int max_votes = 0;
    int winner_id = -1;
    for (i = 0; i < num_candidates; i++) {
        if (candidates[i].votes > max_votes) {
            max_votes = candidates[i].votes;
            winner_id = candidates[i].id;
        }
    }

    // Return the winner's ID
    return winner_id;
}

// Function to print the results of the election
void print_results() {
    // Print the name of the winner
    int winner_id = get_winner();
    printf("The winner of the election is: %s\n", candidates[winner_id].name);

    // Print the number of votes for each candidate
    int i;
    for (i = 0; i < num_candidates; i++) {
        printf("%s: %d votes\n", candidates[i].name, candidates[i].votes);
    }
}

// Main function
int main() {
    // Initialize the election system
    init_election_system();

    // Add candidates to the election system
    add_candidate(1, "John Smith");
    add_candidate(2, "Jane Doe");
    add_candidate(3, "Bob Jones");

    // Add voters to the election system
    add_voter(1, 1);
    add_voter(2, 2);
    add_voter(3, 3);

    // Cast votes for candidates
    cast_vote(1, 1);
    cast_vote(2, 2);
    cast_vote(3, 3);

    // Print the results of the election
    print_results();

    return 0;
}