//GPT-4o-mini DATASET v1.0 Category: Electronic Voting System ; Style: rigorous
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_VOTERS 100
#define MAX_CANDIDATES 5

// Structure to hold voter information
typedef struct {
    int voter_id;
    int has_voted;
} Voter;

// Structure to hold candidate information
typedef struct {
    char name[50];
    int votes;
} Candidate;

// Initialize global variables for voting system
Voter voters[MAX_VOTERS];
Candidate candidates[MAX_CANDIDATES];
int total_voters = 0;
int total_candidates = 0;

// Function prototypes
void register_voter(int voter_id);
void register_candidate(const char *name);
void cast_vote(int voter_id, int candidate_index);
void display_results();
void initialize_system();
int find_voter(int voter_id);
int find_candidate(const char *name);

int main() {
    initialize_system();

    // Register candidates
    register_candidate("Alice");
    register_candidate("Bob");
    register_candidate("Charlie");
    register_candidate("Diana");
    register_candidate("Ethan");

    // Register voters
    register_voter(1);
    register_voter(2);
    register_voter(3);

    // Voter casting votes
    cast_vote(1, 0); // Voter 1 votes for Alice
    cast_vote(2, 1); // Voter 2 votes for Bob
    cast_vote(3, 3); // Voter 3 votes for Diana

    // Display the results
    display_results();

    return 0;
}

// Function to initialize the voting system
void initialize_system() {
    total_voters = 0;
    total_candidates = 0;
    memset(voters, 0, sizeof(voters));
    for (int i = 0; i < MAX_CANDIDATES; i++) {
        candidates[i].votes = 0;
        memset(candidates[i].name, 0, sizeof(candidates[i].name));
    }
}

// Function to register a new voter
void register_voter(int voter_id) {
    if (total_voters < MAX_VOTERS) {
        voters[total_voters].voter_id = voter_id;
        voters[total_voters].has_voted = 0;
        total_voters++;
        printf("Voter %d registered successfully.\n", voter_id);
    } else {
        printf("Maximum voter registration limit reached.\n");
    }
}

// Function to register a new candidate
void register_candidate(const char *name) {
    if (total_candidates < MAX_CANDIDATES) {
        strncpy(candidates[total_candidates].name, name, sizeof(candidates[total_candidates].name) - 1);
        candidates[total_candidates].votes = 0;
        total_candidates++;
        printf("Candidate %s registered successfully.\n", name);
    } else {
        printf("Maximum candidate registration limit reached.\n");
    }
}

// Function to cast a vote for a candidate
void cast_vote(int voter_id, int candidate_index) {
    int voter_index = find_voter(voter_id);
    if (voter_index == -1) {
        printf("Voter ID %d not found.\n", voter_id);
        return;
    }

    if (voters[voter_index].has_voted) {
        printf("Voter ID %d has already voted.\n", voter_id);
        return;
    }

    if (candidate_index < 0 || candidate_index >= total_candidates) {
        printf("Invalid candidate index.\n");
        return;
    }

    voters[voter_index].has_voted = 1;
    candidates[candidate_index].votes++;
    printf("Voter ID %d voted for %s.\n", voter_id, candidates[candidate_index].name);
}

// Function to find a voter by voter ID
int find_voter(int voter_id) {
    for (int i = 0; i < total_voters; i++) {
        if (voters[i].voter_id == voter_id) {
            return i;
        }
    }
    return -1; // Voter not found
}

// Function to display the voting results
void display_results() {
    printf("\nVoting Results:\n");
    for (int i = 0; i < total_candidates; i++) {
        printf("%s: %d votes\n", candidates[i].name, candidates[i].votes);
    }

    // Determine the winner
    int max_votes = -1;
    char winner[50];
    for (int i = 0; i < total_candidates; i++) {
        if (candidates[i].votes > max_votes) {
            max_votes = candidates[i].votes;
            strncpy(winner, candidates[i].name, sizeof(winner) - 1);
        }
    }
    
    printf("Winner: %s with %d votes\n", winner, max_votes);
}