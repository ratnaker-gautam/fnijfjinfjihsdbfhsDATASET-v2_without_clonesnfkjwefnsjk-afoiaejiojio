//Gemma-7B DATASET v1.0 Category: Electronic Voting System ; Style: multiplayer
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_VOTES 10

// Define a structure for a voter
typedef struct voter {
    char name[20];
    int vote;
} voter;

// Create a list of voters
voter voters[MAX_VOTES];

// Function to add a voter
void addVoter(char *name, int vote) {
    for (int i = 0; i < MAX_VOTES; i++) {
        if (voters[i].name == NULL) {
            strcpy(voters[i].name, name);
            voters[i].vote = vote;
            return;
        }
    }

    // If all slots are full, print an error message
    printf("Error: The voter list is full.\n");
}

// Function to vote
void vote(char *name, int vote) {
    for (int i = 0; i < MAX_VOTES; i++) {
        if (strcmp(voters[i].name, name) == 0) {
            voters[i].vote = vote;
            return;
        }
    }

    // If the voter is not found, print an error message
    printf("Error: The voter is not found.\n");
}

// Function to display the results
void displayResults() {
    int totalVotes = 0;
    for (int i = 0; i < MAX_VOTES; i++) {
        if (voters[i].name != NULL) {
            totalVotes++;
            printf("%s: %d vote(s)\n", voters[i].name, voters[i].vote);
        }
    }

    // Print the total number of votes
    printf("Total votes: %d\n", totalVotes);
}

int main() {
    // Add voters
    addVoter("John Doe", 5);
    addVoter("Jane Doe", 3);
    addVoter("Bill Smith", 2);

    // Vote
    vote("John Doe", 7);
    vote("Jane Doe", 4);

    // Display results
    displayResults();

    return 0;
}