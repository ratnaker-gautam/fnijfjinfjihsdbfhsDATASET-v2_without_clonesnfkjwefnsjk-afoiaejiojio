//GEMINI-pro DATASET v1.0 Category: Electronic Voting System ; Style: configurable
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
    char name[50];
    int voted;
} Voter;

// Define the global variables
Candidate candidates[MAX_CANDIDATES];
Voter voters[MAX_VOTERS];
int num_candidates, num_voters;

// Function to initialize the candidates and voters
void initialize() {
    // Initialize the candidates
    strcpy(candidates[0].name, "John Smith");
    candidates[0].votes = 0;
    strcpy(candidates[1].name, "Jane Doe");
    candidates[1].votes = 0;
    strcpy(candidates[2].name, "Mark Johnson");
    candidates[2].votes = 0;
    strcpy(candidates[3].name, "Mary Johnson");
    candidates[3].votes = 0;
    strcpy(candidates[4].name, "Thomas Brown");
    candidates[4].votes = 0;

    // Initialize the voters
    strcpy(voters[0].name, "Bob Johnson");
    voters[0].voted = 0;
    strcpy(voters[1].name, "Alice Johnson");
    voters[1].voted = 0;
    strcpy(voters[2].name, "Tom Smith");
    voters[2].voted = 0;
    strcpy(voters[3].name, "Susan Smith");
    voters[3].voted = 0;
    strcpy(voters[4].name, "David Johnson");
    voters[4].voted = 0;

    // Set the number of candidates and voters
    num_candidates = 5;
    num_voters = 5;
}

// Function to print the candidates and their votes
void print_candidates() {
    printf("Candidates:\n");
    for (int i = 0; i < num_candidates; i++) {
        printf("%s: %d votes\n", candidates[i].name, candidates[i].votes);
    }
}

// Function to get the index of a candidate by name
int get_candidate_index(char *name) {
    for (int i = 0; i < num_candidates; i++) {
        if (strcmp(candidates[i].name, name) == 0) {
            return i;
        }
    }
    return -1;
}

// Function to get the index of a voter by name
int get_voter_index(char *name) {
    for (int i = 0; i < num_voters; i++) {
        if (strcmp(voters[i].name, name) == 0) {
            return i;
        }
    }
    return -1;
}

// Function to vote for a candidate
void vote(char *candidate_name, char *voter_name) {
    // Get the index of the candidate and voter
    int candidate_index = get_candidate_index(candidate_name);
    int voter_index = get_voter_index(voter_name);

    // Check if the candidate and voter exist
    if (candidate_index == -1) {
        printf("Candidate %s does not exist.\n", candidate_name);
        return;
    }
    if (voter_index == -1) {
        printf("Voter %s does not exist.\n", voter_name);
        return;
    }

    // Check if the voter has already voted
    if (voters[voter_index].voted == 1) {
        printf("Voter %s has already voted.\n", voter_name);
        return;
    }

    // Increment the vote count for the candidate
    candidates[candidate_index].votes++;

    // Mark the voter as having voted
    voters[voter_index].voted = 1;

    printf("Vote recorded.\n");
}

// Function to print the results of the election
void print_results() {
    // Find the winner
    int max_votes = 0;
    int winner_index = -1;
    for (int i = 0; i < num_candidates; i++) {
        if (candidates[i].votes > max_votes) {
            max_votes = candidates[i].votes;
            winner_index = i;
        }
    }

    // Print the winner
    printf("The winner is %s with %d votes.\n", candidates[winner_index].name, max_votes);
}

// Function to run the election
void run_election() {
    // Initialize the candidates and voters
    initialize();

    // Get the votes from the voters
    char candidate_name[50];
    char voter_name[50];
    while (1) {
        printf("Enter the name of the candidate you want to vote for: ");
        scanf("%s", candidate_name);
        printf("Enter your name: ");
        scanf("%s", voter_name);
        vote(candidate_name, voter_name);
        printf("Do you want to vote again? (y/n) ");
        char choice[2];
        scanf("%s", choice);
        if (strcmp(choice, "n") == 0) {
            break;
        }
    }

    // Print the results of the election
    print_results();
}

// Main function
int main() {
    // Run the election
    run_election();

    return 0;
}