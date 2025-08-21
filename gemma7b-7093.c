//Gemma-7B DATASET v1.0 Category: Electronic Voting System ; Style: cheerful
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

// Define the maximum number of voters
#define MAX_VOTERS 100

// Define the maximum number of votes a voter can cast
#define MAX_VOTES 5

// Define the structure of a voter
typedef struct Voter {
    char name[20];
    int votes[MAX_VOTES];
    int hasVoted;
} Voter;

// Create an array of voters
Voter voters[MAX_VOTERS];

// Function to add a voter
void addVoter(char *name) {
    int i = 0;
    for (i = 0; i < MAX_VOTERS; i++) {
        if (voters[i].hasVoted == 0) {
            strcpy(voters[i].name, name);
            voters[i].hasVoted = 1;
            return;
        }
    }

    // If there are no available voters, print an error message
    printf("Error: The maximum number of voters has been reached.\n");
}

// Function to cast a vote
void castVote(char *name, int vote) {
    int i = 0;
    for (i = 0; i < MAX_VOTERS; i++) {
        if (strcmp(voters[i].name, name) == 0 && voters[i].hasVoted == 1) {
            if (voters[i].votes[vote] == 0) {
                voters[i].votes[vote] = 1;
                return;
            } else {
                printf("Error: You have already voted for that candidate.\n");
            }
        }
    }

    // If the voter is not found, print an error message
    printf("Error: The voter does not exist.\n");
}

// Function to display the results
void displayResults() {
    int i = 0;
    int totalVotes = 0;
    for (i = 0; i < MAX_VOTERS; i++) {
        if (voters[i].hasVoted) {
            totalVotes++;
        }
    }

    printf("Total number of votes: %d\n", totalVotes);

    for (i = 0; i < MAX_VOTERS; i++) {
        if (voters[i].hasVoted) {
            printf("%s: %d votes\n", voters[i].name, voters[i].votes[0] + voters[i].votes[1] + voters[i].votes[2] + voters[i].votes[3] + voters[i].votes[4]);
        }
    }
}

int main() {
    // Add some voters
    addVoter("John Doe");
    addVoter("Jane Doe");
    addVoter("Bill Smith");

    // Cast some votes
    castVote("John Doe", 0);
    castVote("Jane Doe", 1);
    castVote("Bill Smith", 2);

    // Display the results
    displayResults();

    return 0;
}