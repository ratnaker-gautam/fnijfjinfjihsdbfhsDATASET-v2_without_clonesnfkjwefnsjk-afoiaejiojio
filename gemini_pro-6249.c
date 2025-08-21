//GEMINI-pro DATASET v1.0 Category: Electronic Voting System ; Style: happy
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
} candidate_t;

// Define the structure of a voter
typedef struct {
    char name[50];
    int voted;
} voter_t;

// Define the array of candidates
candidate_t candidates[MAX_CANDIDATES];

// Define the array of voters
voter_t voters[MAX_VOTERS];

// Initialize the voting system
void init_voting_system() {
    // Initialize the candidates
    for (int i = 0; i < MAX_CANDIDATES; i++) {
        candidates[i].votes = 0;
    }

    // Initialize the voters
    for (int i = 0; i < MAX_VOTERS; i++) {
        voters[i].voted = 0;
    }
}

// Print the results of the election
void print_results() {
    // Find the winner of the election
    int max_votes = 0;
    int winner_index = -1;
    for (int i = 0; i < MAX_CANDIDATES; i++) {
        if (candidates[i].votes > max_votes) {
            max_votes = candidates[i].votes;
            winner_index = i;
        }
    }

    // Print the name of the winner
    printf("The winner of the election is: %s\n", candidates[winner_index].name);
}

// Simulate the voting process
void simulate_voting() {
    // Get the number of voters
    int num_voters;
    printf("Enter the number of voters: ");
    scanf("%d", &num_voters);

    // Get the votes from the voters
    for (int i = 0; i < num_voters; i++) {
        // Get the voter's name
        printf("Enter the name of voter %d: ", i + 1);
        scanf("%s", voters[i].name);

        // Get the voter's vote
        int vote;
        printf("Enter the vote of voter %d (1-%d): ", i + 1, MAX_CANDIDATES);
        scanf("%d", &vote);

        // Increment the vote count for the selected candidate
        candidates[vote - 1].votes++;

        // Mark the voter as having voted
        voters[i].voted = 1;
    }
}

// Main function
int main() {
    // Initialize the voting system
    init_voting_system();

    // Simulate the voting process
    simulate_voting();

    // Print the results of the election
    print_results();

    return 0;
}