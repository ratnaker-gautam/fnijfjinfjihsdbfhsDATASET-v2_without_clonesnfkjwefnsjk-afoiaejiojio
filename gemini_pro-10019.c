//GEMINI-pro DATASET v1.0 Category: Electronic Voting System ; Style: all-encompassing
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

// Define the maximum number of candidates and voters
#define MAX_CANDIDATES 10
#define MAX_VOTERS 100

// Define the structure of a candidate
typedef struct {
    char name[50];    // The name of the candidate
    int votes;        // The number of votes received by the candidate
} Candidate;

// Define the structure of a voter
typedef struct {
    char name[50];    // The name of the voter
    int voted;        // Whether the voter has voted (0 = no, 1 = yes)
} Voter;

// Define the array of candidates
Candidate candidates[MAX_CANDIDATES];

// Define the array of voters
Voter voters[MAX_VOTERS];

// Define the number of candidates and voters
int num_candidates = 0;
int num_voters = 0;

// Function to add a candidate to the list
void add_candidate(char *name) {
    // Check if the number of candidates has reached the maximum
    if (num_candidates >= MAX_CANDIDATES) {
        printf("Error: Maximum number of candidates reached.\n");
        return;
    }

    // Add the candidate to the list
    strcpy(candidates[num_candidates].name, name);
    candidates[num_candidates].votes = 0;
    num_candidates++;
}

// Function to add a voter to the list
void add_voter(char *name) {
    // Check if the number of voters has reached the maximum
    if (num_voters >= MAX_VOTERS) {
        printf("Error: Maximum number of voters reached.\n");
        return;
    }

    // Add the voter to the list
    strcpy(voters[num_voters].name, name);
    voters[num_voters].voted = 0;
    num_voters++;
}

// Function to print the list of candidates
void print_candidates() {
    printf("Candidates:\n");
    for (int i = 0; i < num_candidates; i++) {
        printf("%d. %s\n", i + 1, candidates[i].name);
    }
}

// Function to print the list of voters
void print_voters() {
    printf("Voters:\n");
    for (int i = 0; i < num_voters; i++) {
        printf("%d. %s\n", i + 1, voters[i].name);
    }
}

// Function to cast a vote
void cast_vote(int voter_index, int candidate_index) {
    // Check if the voter has already voted
    if (voters[voter_index].voted) {
        printf("Error: Voter has already voted.\n");
        return;
    }

    // Check if the candidate index is valid
    if (candidate_index < 0 || candidate_index >= num_candidates) {
        printf("Error: Invalid candidate index.\n");
        return;
    }

    // Cast the vote
    candidates[candidate_index].votes++;
    voters[voter_index].voted = 1;
}

// Function to get the winner of the election
Candidate *get_winner() {
    // Find the candidate with the highest number of votes
    Candidate *winner = NULL;
    int max_votes = 0;
    for (int i = 0; i < num_candidates; i++) {
        if (candidates[i].votes > max_votes) {
            winner = &candidates[i];
            max_votes = candidates[i].votes;
        }
    }

    return winner;
}

// Function to print the results of the election
void print_results() {
    printf("Results:\n");
    for (int i = 0; i < num_candidates; i++) {
        printf("%s: %d votes\n", candidates[i].name, candidates[i].votes);
    }

    Candidate *winner = get_winner();
    printf("Winner: %s\n", winner->name);
}

int main() {
    // Add some candidates to the list
    add_candidate("John Smith");
    add_candidate("Jane Doe");
    add_candidate("Bob Jones");

    // Add some voters to the list
    add_voter("Alice");
    add_voter("Bob");
    add_voter("Carol");

    // Print the list of candidates and voters
    print_candidates();
    print_voters();

    // Cast some votes
    cast_vote(0, 0);
    cast_vote(1, 1);
    cast_vote(2, 2);

    // Print the results of the election
    print_results();

    return 0;
}