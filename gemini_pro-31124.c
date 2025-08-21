//GEMINI-pro DATASET v1.0 Category: Electronic Voting System ; Style: portable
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
    int id;
    int voted;
} Voter;

// Function to initialize the candidates
void initialize_candidates(Candidate candidates[], int num_candidates) {
    for (int i = 0; i < num_candidates; i++) {
        strcpy(candidates[i].name, "");
        candidates[i].votes = 0;
    }
}

// Function to initialize the voters
void initialize_voters(Voter voters[], int num_voters) {
    for (int i = 0; i < num_voters; i++) {
        voters[i].id = i + 1;
        voters[i].voted = 0;
    }
}

// Function to add a candidate
void add_candidate(Candidate candidates[], int *num_candidates, char name[]) {
    if (*num_candidates < MAX_CANDIDATES) {
        strcpy(candidates[*num_candidates].name, name);
        (*num_candidates)++;
    } else {
        printf("Error: Maximum number of candidates reached.\n");
    }
}

// Function to vote for a candidate
void vote(Candidate candidates[], Voter voters[], int num_candidates, int num_voters, int voter_id, int candidate_id) {
    if (voter_id > 0 && voter_id <= num_voters && !voters[voter_id - 1].voted) {
        if (candidate_id > 0 && candidate_id <= num_candidates) {
            candidates[candidate_id - 1].votes++;
            voters[voter_id - 1].voted = 1;
        } else {
            printf("Error: Invalid candidate ID.\n");
        }
    } else {
        printf("Error: Invalid voter ID or voter has already voted.\n");
    }
}

// Function to print the results
void print_results(Candidate candidates[], int num_candidates) {
    printf("Election Results:\n");
    for (int i = 0; i < num_candidates; i++) {
        printf("%s: %d votes\n", candidates[i].name, candidates[i].votes);
    }
}

// Main function
int main() {
    // Initialize the candidates and voters
    Candidate candidates[MAX_CANDIDATES];
    Voter voters[MAX_VOTERS];
    int num_candidates = 0;
    int num_voters = 0;
    initialize_candidates(candidates, MAX_CANDIDATES);
    initialize_voters(voters, MAX_VOTERS);

    // Add candidates
    add_candidate(candidates, &num_candidates, "John Doe");
    add_candidate(candidates, &num_candidates, "Jane Doe");
    add_candidate(candidates, &num_candidates, "Bob Smith");

    // Allow voters to vote
    vote(candidates, voters, num_candidates, num_voters, 1, 1);
    vote(candidates, voters, num_candidates, num_voters, 2, 2);
    vote(candidates, voters, num_candidates, num_voters, 3, 3);
    vote(candidates, voters, num_candidates, num_voters, 4, 1);
    vote(candidates, voters, num_candidates, num_voters, 5, 2);

    // Print the results
    print_results(candidates, num_candidates);

    return 0;
}