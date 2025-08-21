//GEMINI-pro DATASET v1.0 Category: Electronic Voting System ; Style: portable
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

// Structure to store candidate details
typedef struct candidate {
    char name[50];
    int votes;
} candidate;

// Global variables
candidate candidates[10];  // Array of candidates
int numCandidates = 0;     // Number of candidates
int numVoters = 0;         // Number of voters

// Function to add a candidate
void addCandidate(char *name) {
    strcpy(candidates[numCandidates].name, name);
    candidates[numCandidates].votes = 0;
    numCandidates++;
}

// Function to cast a vote
void castVote(int candidateNum) {
    if (candidateNum >= 0 && candidateNum < numCandidates) {
        candidates[candidateNum].votes++;
        numVoters++;
    } else {
        printf("Invalid candidate number.\n");
    }
}

// Function to get the winner
int getWinner() {
    int maxVotes = 0;
    int winner = -1;
    for (int i = 0; i < numCandidates; i++) {
        if (candidates[i].votes > maxVotes) {
            maxVotes = candidates[i].votes;
            winner = i;
        }
    }
    return winner;
}

// Function to print the results
void printResults() {
    printf("Election Results:\n");
    for (int i = 0; i < numCandidates; i++) {
        printf("%s: %d votes\n", candidates[i].name, candidates[i].votes);
    }
    int winner = getWinner();
    if (winner != -1) {
        printf("Winner: %s\n", candidates[winner].name);
    } else {
        printf("No winner.\n");
    }
}

int main() {
    // Add candidates
    addCandidate("John Doe");
    addCandidate("Jane Smith");
    addCandidate("Bob Jones");

    // Cast votes
    castVote(0);
    castVote(1);
    castVote(2);
    castVote(1);
    castVote(0);

    // Print results
    printResults();

    return 0;
}