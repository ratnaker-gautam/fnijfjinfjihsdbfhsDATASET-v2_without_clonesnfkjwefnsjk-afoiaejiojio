//Code Llama-13B DATASET v1.0 Category: Electronic Voting System ; Style: mathematical
#include <stdio.h>
#include <stdlib.h>
#include <time.h>
#include <string.h>
#include <stdbool.h>

#define MAX_VOTERS 100
#define MAX_CANDIDATES 10

// Voter structure
typedef struct {
    int id;
    char name[50];
    char party[50];
    int vote;
} Voter;

// Candidate structure
typedef struct {
    int id;
    char name[50];
    int votes;
} Candidate;

// Voting system structure
typedef struct {
    Voter voters[MAX_VOTERS];
    Candidate candidates[MAX_CANDIDATES];
    int num_voters;
    int num_candidates;
} VotingSystem;

// Function to add a voter to the system
void add_voter(VotingSystem *system, int id, char *name, char *party) {
    // Check if the voter already exists
    for (int i = 0; i < system->num_voters; i++) {
        if (system->voters[i].id == id) {
            printf("Voter already exists!\n");
            return;
        }
    }

    // Add the voter to the system
    Voter voter = {id, name, party, 0};
    system->voters[system->num_voters] = voter;
    system->num_voters++;
}

// Function to add a candidate to the system
void add_candidate(VotingSystem *system, int id, char *name) {
    // Check if the candidate already exists
    for (int i = 0; i < system->num_candidates; i++) {
        if (system->candidates[i].id == id) {
            printf("Candidate already exists!\n");
            return;
        }
    }

    // Add the candidate to the system
    Candidate candidate = {id, name, 0};
    system->candidates[system->num_candidates] = candidate;
    system->num_candidates++;
}

// Function to vote for a candidate
void vote(VotingSystem *system, int voter_id, int candidate_id) {
    // Check if the voter and candidate exist
    bool voter_exists = false;
    bool candidate_exists = false;
    for (int i = 0; i < system->num_voters; i++) {
        if (system->voters[i].id == voter_id) {
            voter_exists = true;
        }
    }
    for (int i = 0; i < system->num_candidates; i++) {
        if (system->candidates[i].id == candidate_id) {
            candidate_exists = true;
        }
    }
    if (!voter_exists || !candidate_exists) {
        printf("Voter or candidate does not exist!\n");
        return;
    }

    // Add the vote to the candidate
    for (int i = 0; i < system->num_candidates; i++) {
        if (system->candidates[i].id == candidate_id) {
            system->candidates[i].votes++;
            break;
        }
    }

    // Mark the voter as having voted
    for (int i = 0; i < system->num_voters; i++) {
        if (system->voters[i].id == voter_id) {
            system->voters[i].vote = candidate_id;
            break;
        }
    }
}

// Function to display the results
void display_results(VotingSystem *system) {
    printf("Voting results:\n");
    for (int i = 0; i < system->num_candidates; i++) {
        printf("Candidate %d: %s (%d votes)\n", system->candidates[i].id, system->candidates[i].name, system->candidates[i].votes);
    }
}

int main() {
    // Initialize the voting system
    VotingSystem system;
    system.num_voters = 0;
    system.num_candidates = 0;

    // Add voters and candidates
    add_voter(&system, 1, "John", "Democrat");
    add_voter(&system, 2, "Jane", "Republican");
    add_voter(&system, 3, "Bob", "Independent");
    add_candidate(&system, 1, "Alice");
    add_candidate(&system, 2, "Bob");
    add_candidate(&system, 3, "Charlie");

    // Vote for candidates
    vote(&system, 1, 1);
    vote(&system, 2, 2);
    vote(&system, 3, 3);

    // Display the results
    display_results(&system);

    return 0;
}