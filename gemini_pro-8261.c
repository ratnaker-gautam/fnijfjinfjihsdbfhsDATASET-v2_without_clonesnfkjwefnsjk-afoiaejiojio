//GEMINI-pro DATASET v1.0 Category: Electronic Voting System ; Style: expert-level
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_VOTERS 100
#define MAX_CANDIDATES 10

typedef struct {
    char name[50];
    int votes;
} candidate_t;

typedef struct {
    char name[50];
    char id[10];
    int voted;
} voter_t;

// Global variables
voter_t voters[MAX_VOTERS];
candidate_t candidates[MAX_CANDIDATES];
int num_voters;
int num_candidates;

// Function prototypes
void add_voter(char *name, char *id);
void add_candidate(char *name);
void vote(char *id, char *candidate_name);
void print_results();

int main() {
    // Initialize the system
    num_voters = 0;
    num_candidates = 0;

    // Add some sample voters and candidates
    add_voter("John Doe", "12345");
    add_voter("Jane Smith", "67890");
    add_candidate("Candidate 1");
    add_candidate("Candidate 2");
    add_candidate("Candidate 3");

    // Run the voting process
    while (1) {
        // Get the voter's ID
        char id[10];
        printf("Enter your ID: ");
        scanf("%s", id);

        // Check if the voter is registered
        int voter_index = -1;
        for (int i = 0; i < num_voters; i++) {
            if (strcmp(voters[i].id, id) == 0) {
                voter_index = i;
                break;
            }
        }

        if (voter_index == -1) {
            printf("Invalid ID. Please try again.\n");
            continue;
        }

        // Check if the voter has already voted
        if (voters[voter_index].voted) {
            printf("You have already voted. Thank you for your participation.\n");
            continue;
        }

        // Get the candidate's name
        char candidate_name[50];
        printf("Enter the name of the candidate you want to vote for: ");
        scanf(" %s", candidate_name);

        // Check if the candidate is valid
        int candidate_index = -1;
        for (int i = 0; i < num_candidates; i++) {
            if (strcmp(candidates[i].name, candidate_name) == 0) {
                candidate_index = i;
                break;
            }
        }

        if (candidate_index == -1) {
            printf("Invalid candidate name. Please try again.\n");
            continue;
        }

        // Cast the vote
        vote(id, candidate_name);

        // Print the results
        print_results();
    }

    return 0;
}

void add_voter(char *name, char *id) {
    strcpy(voters[num_voters].name, name);
    strcpy(voters[num_voters].id, id);
    voters[num_voters].voted = 0;
    num_voters++;
}

void add_candidate(char *name) {
    strcpy(candidates[num_candidates].name, name);
    candidates[num_candidates].votes = 0;
    num_candidates++;
}

void vote(char *id, char *candidate_name) {
    // Find the voter's index
    int voter_index = -1;
    for (int i = 0; i < num_voters; i++) {
        if (strcmp(voters[i].id, id) == 0) {
            voter_index = i;
            break;
        }
    }

    // Find the candidate's index
    int candidate_index = -1;
    for (int i = 0; i < num_candidates; i++) {
        if (strcmp(candidates[i].name, candidate_name) == 0) {
            candidate_index = i;
            break;
        }
    }

    // Increment the candidate's vote count
    candidates[candidate_index].votes++;

    // Mark the voter as having voted
    voters[voter_index].voted = 1;
}

void print_results() {
    printf("\nElection Results:\n");
    for (int i = 0; i < num_candidates; i++) {
        printf("%s: %d votes\n", candidates[i].name, candidates[i].votes);
    }
    printf("\n");
}