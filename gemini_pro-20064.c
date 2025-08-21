//GEMINI-pro DATASET v1.0 Category: Electronic Voting System ; Style: thoughtful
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
} candidate;

// Define the structure of a voter
typedef struct {
    char name[50];
    int has_voted;
    int vote;
} voter;

// Define the global variables
candidate candidates[MAX_CANDIDATES];
voter voters[MAX_VOTERS];
int num_candidates;
int num_voters;

// Function to initialize the election
void initialize_election() {
    // Initialize the candidates
    strcpy(candidates[0].name, "Candidate 1");
    candidates[0].votes = 0;
    strcpy(candidates[1].name, "Candidate 2");
    candidates[1].votes = 0;
    strcpy(candidates[2].name, "Candidate 3");
    candidates[2].votes = 0;
    num_candidates = 3;

    // Initialize the voters
    for (int i = 0; i < MAX_VOTERS; i++) {
        strcpy(voters[i].name, "");
        voters[i].has_voted = 0;
        voters[i].vote = -1;
    }
    num_voters = 0;
}

// Function to add a candidate
void add_candidate(char *name) {
    if (num_candidates >= MAX_CANDIDATES) {
        printf("Error: Maximum number of candidates reached.\n");
    } else {
        strcpy(candidates[num_candidates].name, name);
        candidates[num_candidates].votes = 0;
        num_candidates++;
    }
}

// Function to add a voter
void add_voter(char *name) {
    if (num_voters >= MAX_VOTERS) {
        printf("Error: Maximum number of voters reached.\n");
    } else {
        strcpy(voters[num_voters].name, name);
        voters[num_voters].has_voted = 0;
        voters[num_voters].vote = -1;
        num_voters++;
    }
}

// Function to cast a vote
void cast_vote(char *name, int candidate_id) {
    // Find the voter
    int voter_id = -1;
    for (int i = 0; i < num_voters; i++) {
        if (strcmp(voters[i].name, name) == 0) {
            voter_id = i;
            break;
        }
    }

    // Check if the voter has already voted
    if (voter_id == -1 || voters[voter_id].has_voted) {
        printf("Error: Voter not found or has already voted.\n");
    } else {
        // Cast the vote
        voters[voter_id].has_voted = 1;
        voters[voter_id].vote = candidate_id;
        candidates[candidate_id].votes++;
    }
}

// Function to print the results
void print_results() {
    // Find the winner
    int winner_id = -1;
    int max_votes = -1;
    for (int i = 0; i < num_candidates; i++) {
        if (candidates[i].votes > max_votes) {
            winner_id = i;
            max_votes = candidates[i].votes;
        }
    }

    // Print the results
    printf("The winner is: %s\n", candidates[winner_id].name);
    printf("Total votes: %d\n", max_votes);
    for (int i = 0; i < num_candidates; i++) {
        printf("%s: %d votes\n", candidates[i].name, candidates[i].votes);
    }
}

// Main function
int main() {
    // Initialize the election
    initialize_election();

    // Add some candidates
    add_candidate("Candidate 1");
    add_candidate("Candidate 2");
    add_candidate("Candidate 3");

    // Add some voters
    add_voter("Voter 1");
    add_voter("Voter 2");
    add_voter("Voter 3");

    // Cast some votes
    cast_vote("Voter 1", 0);
    cast_vote("Voter 2", 1);
    cast_vote("Voter 3", 2);

    // Print the results
    print_results();

    return 0;
}