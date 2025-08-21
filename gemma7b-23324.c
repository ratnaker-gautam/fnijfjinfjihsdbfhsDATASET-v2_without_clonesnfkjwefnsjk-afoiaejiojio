//Gemma-7B DATASET v1.0 Category: Electronic Voting System ; Style: creative
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

// Define the structure of a voter
typedef struct voter {
    char name[20];
    int vote;
} voter;

// Create an array of voters
voter voters[100];

// Function to add a voter
void addVoter(char *name, int vote) {
    int i = 0;
    for (; i < 100; i++) {
        if (voters[i].name[0] == '\0') {
            strcpy(voters[i].name, name);
            voters[i].vote = vote;
            return;
        }
    }

    // If no space is available, print an error message
    printf("Error: No space for voter.\n");
}

// Function to vote
void vote(char *name, int choice) {
    int i = 0;
    for (; i < 100; i++) {
        if (strcmp(voters[i].name, name) == 0) {
            voters[i].vote = choice;
            return;
        }
    }

    // If the voter is not found, print an error message
    printf("Error: Voter not found.\n");
}

// Function to display the results
void displayResults() {
    int i = 0;
    int totalVotes = 0;
    for (; i < 100; i++) {
        if (voters[i].name[0] != '\0') {
            totalVotes++;
            printf("%s voted for %d.\n", voters[i].name, voters[i].vote);
        }
    }

    // Print the total number of votes
    printf("Total number of votes: %d\n", totalVotes);
}

int main() {
    // Add some voters
    addVoter("John Doe", 1);
    addVoter("Jane Doe", 2);
    addVoter("Bob Smith", 3);

    // Vote
    vote("John Doe", 2);
    vote("Jane Doe", 1);

    // Display the results
    displayResults();

    return 0;
}