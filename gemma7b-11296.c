//Gemma-7B DATASET v1.0 Category: Electronic Voting System ; Style: beginner-friendly
#include <stdio.h>
#include <stdlib.h>

// Define the maximum number of voters
#define MAX_VOTERS 100

// Define the maximum number of votes
#define MAX_VOTES 10

// Define the structure of a voter
typedef struct Voter {
    char name[20];
    int vote;
    int hasVoted;
} Voter;

// Create an array of voters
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

    // If all voters have voted, return an error
    return;
}

// Function to vote
void vote(int vote) {
    for (int i = 0; i < MAX_VOTERS; i++) {
        if (strcmp(voters[i].name, "John Doe") == 0) {
            if (voters[i].hasVoted == 0) {
                voters[i].vote = vote;
                voters[i].hasVoted = 1;
                return;
            }
        }
    }

    // If the voter does not exist or has already voted, return an error
    return;
}

int main() {
    // Add voters
    addVoter("John Doe");
    addVoter("Jane Doe");
    addVoter("Bill Smith");

    // Vote
    vote(1);
    vote(2);
    vote(3);

    // Print the results
    for (int i = 0; i < MAX_VOTERS; i++) {
        printf("%s voted %d\n", voters[i].name, voters[i].vote);
    }

    return 0;
}