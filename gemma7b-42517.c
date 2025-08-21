//Gemma-7B DATASET v1.0 Category: Electronic Voting System ; Style: all-encompassing
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

// Define the maximum number of voters
#define MAX_VOTERS 100

// Define the maximum number of votes per voter
#define MAX_VOTES 5

// Define the structure of a voter
typedef struct voter {
    char name[50];
    int votes[MAX_VOTES];
    int hasVoted;
} voter;

// Create an array of voters
voter voters[MAX_VOTERS];

// Function to add a voter
void addVoter(char *name) {
    for (int i = 0; i < MAX_VOTERS; i++) {
        if (voters[i].hasVoted == 0) {
            strcpy(voters[i].name, name);
            voters[i].hasVoted = 1;
            return;
        }
    }

    // If no space is available, print an error message
    printf("Error: Unable to add voter.\n");
}

// Function to vote
void vote(char *name, int vote) {
    for (int i = 0; i < MAX_VOTERS; i++) {
        if (strcmp(voters[i].name, name) == 0) {
            if (voters[i].votes[vote] == 0) {
                voters[i].votes[vote] = 1;
                return;
            }
        }
    }

    // If the voter does not exist or has already voted, print an error message
    printf("Error: Unable to vote.\n");
}

// Function to display the results
void displayResults() {
    int totalVotes = 0;
    for (int i = 0; i < MAX_VOTERS; i++) {
        for (int j = 0; j < MAX_VOTES; j++) {
            if (voters[i].votes[j] == 1) {
                totalVotes++;
            }
        }
    }

    printf("Total number of votes: %d\n", totalVotes);

    // Print the results of each candidate
    for (int i = 0; i < MAX_VOTERS; i++) {
        printf("%s: %d votes\n", voters[i].name, voters[i].votes[0] + voters[i].votes[1] + voters[i].votes[2]);
    }
}

int main() {
    // Add voters
    addVoter("John Doe");
    addVoter("Jane Doe");
    addVoter("Bob Smith");

    // Vote
    vote("John Doe", 1);
    vote("Jane Doe", 2);
    vote("Bob Smith", 2);

    // Display results
    displayResults();

    return 0;
}