//Gemma-7B DATASET v1.0 Category: Electronic Voting System ; Style: Alan Turing
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

// Define a structure to store voter information
typedef struct Voter {
    char name[20];
    int vote;
} Voter;

// Create an array of voters
Voter voters[100];

// Function to add a voter
void addVoter(char* name, int vote) {
    for (int i = 0; i < 100; i++) {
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
void vote(char* name) {
    for (int i = 0; i < 100; i++) {
        if (strcmp(voters[i].name, name) == 0) {
            voters[i].vote++;
            return;
        }
    }

    // If voter not found, display error
    printf("Error: Voter not found.\n");
}

// Function to display results
void displayResults() {
    int totalVotes = 0;
    for (int i = 0; i < 100; i++) {
        if (voters[i].name) {
            totalVotes++;
            printf("%s: %d votes\n", voters[i].name, voters[i].vote);
        }
    }

    printf("Total Votes: %d\n", totalVotes);
}

int main() {
    // Add voters
    addVoter("John Doe", 1);
    addVoter("Jane Doe", 2);
    addVoter("Bob Smith", 3);

    // Vote
    vote("John Doe");
    vote("Jane Doe");

    // Display results
    displayResults();

    return 0;
}