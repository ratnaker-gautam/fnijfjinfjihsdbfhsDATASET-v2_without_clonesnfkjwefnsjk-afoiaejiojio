//GEMINI-pro DATASET v1.0 Category: Electronic Voting System ; Style: future-proof
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

// Define the maximum number of candidates and voters
#define MAX_CANDIDATES 10
#define MAX_VOTERS 100

// Define the data structures for the candidate and voter
typedef struct {
    char name[50];
    int votes;
} Candidate;

typedef struct {
    char name[50];
    int candidate_id;
} Voter;

// Declare the arrays to store the candidates and voters
Candidate candidates[MAX_CANDIDATES];
Voter voters[MAX_VOTERS];

// Declare the function prototypes
void add_candidate(char *name);
void add_voter(char *name, int candidate_id);
void cast_vote(int voter_id, int candidate_id);
void print_results();

// Main function
int main() {
    // Initialize the candidates array
    for (int i = 0; i < MAX_CANDIDATES; i++) {
        candidates[i].name[0] = '\0';
        candidates[i].votes = 0;
    }

    // Initialize the voters array
    for (int i = 0; i < MAX_VOTERS; i++) {
        voters[i].name[0] = '\0';
        voters[i].candidate_id = -1;
    }

    // Add candidates to the array
    add_candidate("John Doe");
    add_candidate("Jane Doe");
    add_candidate("Bob Smith");

    // Add voters to the array
    add_voter("Alice", 1);
    add_voter("Bob", 2);
    add_voter("Carol", 3);

    // Cast votes
    cast_vote(1, 1);
    cast_vote(2, 2);
    cast_vote(3, 3);

    // Print the results
    print_results();

    return 0;
}

// Function to add a candidate to the array
void add_candidate(char *name) {
    for (int i = 0; i < MAX_CANDIDATES; i++) {
        if (candidates[i].name[0] == '\0') {
            strcpy(candidates[i].name, name);
            break;
        }
    }
}

// Function to add a voter to the array
void add_voter(char *name, int candidate_id) {
    for (int i = 0; i < MAX_VOTERS; i++) {
        if (voters[i].name[0] == '\0') {
            strcpy(voters[i].name, name);
            voters[i].candidate_id = candidate_id;
            break;
        }
    }
}

// Function to cast a vote
void cast_vote(int voter_id, int candidate_id) {
    for (int i = 0; i < MAX_CANDIDATES; i++) {
        if (candidates[i].name[0] != '\0' && candidates[i].votes == 0) {
            candidates[i].votes = 1;
            break;
        }
    }
}

// Function to print the results
void print_results() {
    for (int i = 0; i < MAX_CANDIDATES; i++) {
        if (candidates[i].name[0] != '\0') {
            printf("%s: %d votes\n", candidates[i].name, candidates[i].votes);
        }
    }
}