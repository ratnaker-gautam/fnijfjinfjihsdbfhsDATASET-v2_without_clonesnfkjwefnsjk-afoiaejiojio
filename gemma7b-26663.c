//Gemma-7B DATASET v1.0 Category: Electronic Voting System ; Style: retro
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

// Define a structure for a voter
typedef struct voter {
    char name[50];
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
    printf("Error: Voter list full.\n");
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
    printf("Error: Voter not found.\n");
}

// Function to tally votes
int tallyVotes() {
    int i = 0;
    int totalVotes = 0;
    for (; i < 100; i++) {
        totalVotes += voters[i].vote;
    }
    return totalVotes;
}

// Main function
int main() {
    // Add voters
    addVoter("John Doe", 1);
    addVoter("Jane Doe", 2);
    addVoter("Bob Smith", 3);

    // Vote
    vote("John Doe", 2);
    vote("Jane Doe", 3);

    // Tally votes
    int totalVotes = tallyVotes();
    printf("Total votes: %d\n", totalVotes);

    return 0;
}