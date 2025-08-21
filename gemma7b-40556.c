//Gemma-7B DATASET v1.0 Category: Electronic Voting System ; Style: calm
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

// Define the number of voters
#define NUM_VOTERS 100

// Define the structure of a voter
typedef struct Voter {
    char name[20];
    int vote;
} Voter;

// Create an array of voters
Voter voters[NUM_VOTERS];

// Function to add a voter
void addVoter(char *name, int vote) {
    for (int i = 0; i < NUM_VOTERS; i++) {
        if (voters[i].name == NULL) {
            strcpy(voters[i].name, name);
            voters[i].vote = vote;
            return;
        }
    }

    // If no empty slots, expand the array
    printf("Error: Voter list is full.\n");
}

// Function to vote
void vote(char *name, int choice) {
    for (int i = 0; i < NUM_VOTERS; i++) {
        if (strcmp(voters[i].name, name) == 0) {
            voters[i].vote = choice;
            return;
        }
    }

    // If voter not found, error
    printf("Error: Voter not found.\n");
}

// Function to display results
void displayResults() {
    int totalVotes = 0;
    for (int i = 0; i < NUM_VOTERS; i++) {
        totalVotes += voters[i].vote;
    }

    printf("Total votes: %d\n", totalVotes);

    // Print the winner
    int winner = -1;
    for (int i = 0; i < NUM_VOTERS; i++) {
        if (voters[i].vote > winner) {
            winner = voters[i].vote;
        }
    }

    if (winner == -1) {
        printf("No winner.\n");
    } else {
        printf("Winner: Candidate %d\n", winner);
    }
}

int main() {
    // Add voters
    addVoter("John Doe", 1);
    addVoter("Jane Doe", 2);
    addVoter("Peter Pan", 3);

    // Vote
    vote("John Doe", 2);
    vote("Jane Doe", 1);

    // Display results
    displayResults();

    return 0;
}