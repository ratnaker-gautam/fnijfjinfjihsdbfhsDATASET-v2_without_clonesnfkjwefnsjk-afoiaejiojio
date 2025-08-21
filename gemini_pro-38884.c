//GEMINI-pro DATASET v1.0 Category: Electronic Voting System ; Style: relaxed
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

// Define the maximum number of candidates and voters
#define MAX_CANDIDATES 10
#define MAX_VOTERS 100

// Define the data structures for candidates and voters
typedef struct {
    char name[50];
    int votes;
} candidate_t;

typedef struct {
    char name[50];
    int candidate_id;
} voter_t;

// Define the global variables
candidate_t candidates[MAX_CANDIDATES];
voter_t voters[MAX_VOTERS];
int num_candidates;
int num_voters;

// Function to add a candidate
void add_candidate(char *name) {
    if (num_candidates >= MAX_CANDIDATES) {
        printf("Error: Maximum number of candidates reached\n");
        return;
    }

    strcpy(candidates[num_candidates].name, name);
    candidates[num_candidates].votes = 0;
    num_candidates++;
}

// Function to add a voter
void add_voter(char *name, int candidate_id) {
    if (num_voters >= MAX_VOTERS) {
        printf("Error: Maximum number of voters reached\n");
        return;
    }

    strcpy(voters[num_voters].name, name);
    voters[num_voters].candidate_id = candidate_id;
    num_voters++;
}

// Function to print the candidates and their votes
void print_candidates() {
    for (int i = 0; i < num_candidates; i++) {
        printf("%s: %d votes\n", candidates[i].name, candidates[i].votes);
    }
}

// Function to print the voters
void print_voters() {
    for (int i = 0; i < num_voters; i++) {
        printf("%s: %d\n", voters[i].name, voters[i].candidate_id);
    }
}

// Function to get the winner of the election
candidate_t get_winner() {
    candidate_t winner;
    winner.votes = 0;

    for (int i = 0; i < num_candidates; i++) {
        if (candidates[i].votes > winner.votes) {
            winner = candidates[i];
        }
    }

    return winner;
}

// Main function
int main() {
    // Add some candidates
    add_candidate("Alice");
    add_candidate("Bob");
    add_candidate("Charlie");

    // Add some voters
    add_voter("Voter 1", 0);
    add_voter("Voter 2", 1);
    add_voter("Voter 3", 2);

    // Print the candidates and their votes
    printf("Candidates:\n");
    print_candidates();

    // Print the voters
    printf("\nVoters:\n");
    print_voters();

    // Get the winner of the election
    candidate_t winner = get_winner();

    // Print the winner
    printf("\nThe winner is: %s\n", winner.name);

    return 0;
}