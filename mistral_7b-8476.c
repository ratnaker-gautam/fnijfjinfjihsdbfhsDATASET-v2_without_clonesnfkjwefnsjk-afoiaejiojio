//MISTRAL-7B DATASET v1.0 Category: Electronic Voting System ; Style: modular
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_CANDIDATES 5
#define MAX_VOTERS 100
#define VOTE_SIZE 2

// Candidate structure
typedef struct {
    char name[50];
    int votes;
} Candidate;

// Voter structure
typedef struct {
    int id;
    char candidate[VOTE_SIZE];
} Voter;

// Initialize candidates
Candidate candidates[MAX_CANDIDATES];

// Initialize voters
Voter voters[MAX_VOTERS];

// Function to initialize candidates
void init_candidates() {
    for (int i = 0; i < MAX_CANDIDATES; i++) {
        strcpy(candidates[i].name, "Candidate");
        candidates[i].votes = 0;
    }
}

// Function to initialize voters
void init_voters() {
    for (int i = 0; i < MAX_VOTERS; i++) {
        voters[i].id = i + 1;
    }
}

// Function to print candidates and their votes
void print_candidates() {
    printf("\n---------------CURRENT VOTE COUNT---------------");
    for (int i = 0; i < MAX_CANDIDATES; i++) {
        printf("\n%s: %d votes", candidates[i].name, candidates[i].votes);
    }
}

// Function to cast a vote
void vote(int voter_id, char candidate_name[]) {
    int index = -1;

    // Find the index of the candidate with the given name
    for (int i = 0; i < MAX_CANDIDATES; i++) {
        if (strcmp(candidates[i].name, candidate_name) == 0) {
            index = i;
            break;
        }
    }

    // If the candidate is not found, print an error message
    if (index == -1) {
        printf("\nError: Invalid candidate name.\n");
        return;
    }

    // Cast the vote
    strcpy(voters[voter_id - 1].candidate, candidate_name);
    candidates[index].votes++;
}

// Main function
int main() {
    init_candidates();
    init_voters();

    // Print initial candidate count
    print_candidates();

    // Allow voters to cast their votes
    for (int i = 0; i < MAX_VOTERS; i++) {
        printf("\nVoter %d, please enter your candidate's name: ", voters[i].id);
        char candidate_name[50];
        scanf("%s", candidate_name);
        vote(voters[i].id, candidate_name);
    }

    // Print final candidate count
    print_candidates();

    return 0;
}