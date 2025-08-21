//Gemma-7B DATASET v1.0 Category: Electronic Voting System ; Style: all-encompassing
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <time.h>

// Define the maximum number of voters
#define MAX_VOTERS 100

// Define the maximum number of votes
#define MAX_VOTES 5

// Define the voter structure
typedef struct Voter {
    char name[50];
    int vote;
    int hasVoted;
} Voter;

// Create a list of voters
Voter voters[MAX_VOTERS];

// Function to add a voter
void addVoter(char *name) {
    for (int i = 0; i < MAX_VOTERS; i++) {
        if (voters[i].hasVoted == 0) {
            strcpy(voters[i].name, name);
            voters[i].hasVoted = 1;
            return;
        }
    }

    // If no free slots, print an error message
    printf("Error: Voter limit reached.\n");
}

// Function to cast a vote
void castVote(char *name, int vote) {
    for (int i = 0; i < MAX_VOTERS; i++) {
        if (strcmp(voters[i].name, name) == 0 && voters[i].hasVoted == 1) {
            voters[i].vote = vote;
            return;
        }
    }

    // If the voter does not exist or has not voted, print an error message
    printf("Error: Invalid voter or vote.\n");
}

// Function to display the results
void displayResults() {
    int totalVotes = 0;
    for (int i = 0; i < MAX_VOTERS; i++) {
        if (voters[i].hasVoted) {
            totalVotes++;
        }
    }

    printf("Total votes: %d\n", totalVotes);

    for (int i = 0; i < MAX_VOTERS; i++) {
        if (voters[i].hasVoted) {
            printf("%s voted for %d\n", voters[i].name, voters[i].vote);
        }
    }
}

int main() {
    // Add voters
    addVoter("John Doe");
    addVoter("Jane Doe");
    addVoter("Bob Smith");

    // Cast votes
    castVote("John Doe", 1);
    castVote("Jane Doe", 2);
    castVote("Bob Smith", 3);

    // Display results
    displayResults();

    return 0;
}