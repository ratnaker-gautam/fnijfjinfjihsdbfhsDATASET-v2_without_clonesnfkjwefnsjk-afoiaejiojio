//Gemma-7B DATASET v1.0 Category: Electronic Voting System ; Style: thoughtful
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

// Define the maximum number of voters
#define MAX_VOTERS 100

// Define the maximum number of votes
#define MAX_VOTES 10

// Define the structure of a voter
typedef struct Voter {
    char name[50];
    int vote;
    int hasVoted;
} Voter;

// Create an array of voters
Voter voters[MAX_VOTERS];

// Function to add a voter
void addVoter(char *name) {
    int i = 0;
    for (; i < MAX_VOTERS; i++) {
        if (voters[i].hasVoted == 0) {
            strcpy(voters[i].name, name);
            voters[i].vote = 0;
            voters[i].hasVoted = 1;
            break;
        }
    }
}

// Function to cast a vote
void castVote(char *name, int vote) {
    int i = 0;
    for (; i < MAX_VOTERS; i++) {
        if (strcmp(voters[i].name, name) == 0 && voters[i].hasVoted == 1) {
            voters[i].vote = vote;
            break;
        }
    }
}

// Function to get the results of the election
void getResults() {
    int i = 0;
    int totalVotes = 0;
    int candidateVotes[MAX_VOTES] = {0};

    for (; i < MAX_VOTERS; i++) {
        totalVotes++;
        candidateVotes[voters[i].vote]++;
    }

    // Print the results
    printf("Total votes: %d\n", totalVotes);
    printf("Candidate votes:\n");
    for (i = 0; i < MAX_VOTES; i++) {
        if (candidateVotes[i] > 0) {
            printf("%d: %d votes\n", i, candidateVotes[i]);
        }
    }
}

int main() {
    // Add voters
    addVoter("John Doe");
    addVoter("Jane Doe");
    addVoter("Bill Smith");

    // Cast votes
    castVote("John Doe", 1);
    castVote("Jane Doe", 2);
    castVote("Bill Smith", 1);

    // Get the results
    getResults();

    return 0;
}