//GEMINI-pro DATASET v1.0 Category: Electronic Voting System ; Style: future-proof
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <stdbool.h>

// Define the maximum number of candidates and voters
#define MAX_CANDIDATES 10
#define MAX_VOTERS 100

// Define the data structures for the candidates and voters
typedef struct {
    char name[50];
    int votes;
} Candidate;

typedef struct {
    char name[50];
    bool hasVoted;
} Voter;

// Define the global variables
Candidate candidates[MAX_CANDIDATES];
Voter voters[MAX_VOTERS];
int numCandidates = 0;
int numVoters = 0;

// Function to add a candidate to the election
void addCandidate(char *name) {
    if (numCandidates >= MAX_CANDIDATES) {
        printf("Error: Maximum number of candidates reached.\n");
        return;
    }

    strcpy(candidates[numCandidates].name, name);
    candidates[numCandidates].votes = 0;
    numCandidates++;
}

// Function to add a voter to the election
void addVoter(char *name) {
    if (numVoters >= MAX_VOTERS) {
        printf("Error: Maximum number of voters reached.\n");
        return;
    }

    strcpy(voters[numVoters].name, name);
    voters[numVoters].hasVoted = false;
    numVoters++;
}

// Function to cast a vote for a candidate
void castVote(char *voterName, char *candidateName) {
    // Find the voter
    int voterIndex = -1;
    for (int i = 0; i < numVoters; i++) {
        if (strcmp(voters[i].name, voterName) == 0) {
            voterIndex = i;
            break;
        }
    }

    // If the voter was not found, return an error
    if (voterIndex == -1) {
        printf("Error: Voter not found.\n");
        return;
    }

    // If the voter has already voted, return an error
    if (voters[voterIndex].hasVoted) {
        printf("Error: Voter has already voted.\n");
        return;
    }

    // Find the candidate
    int candidateIndex = -1;
    for (int i = 0; i < numCandidates; i++) {
        if (strcmp(candidates[i].name, candidateName) == 0) {
            candidateIndex = i;
            break;
        }
    }

    // If the candidate was not found, return an error
    if (candidateIndex == -1) {
        printf("Error: Candidate not found.\n");
        return;
    }

    // Increment the candidate's vote count
    candidates[candidateIndex].votes++;

    // Mark the voter as having voted
    voters[voterIndex].hasVoted = true;
}

// Function to print the election results
void printResults() {
    // Print the header
    printf("Election Results:\n");
    printf("-----------------\n");

    // Print the candidate names and vote counts
    for (int i = 0; i < numCandidates; i++) {
        printf("%s: %d votes\n", candidates[i].name, candidates[i].votes);
    }

    // Find the winner
    int maxVotes = 0;
    char winner[50];
    for (int i = 0; i < numCandidates; i++) {
        if (candidates[i].votes > maxVotes) {
            maxVotes = candidates[i].votes;
            strcpy(winner, candidates[i].name);
        }
    }

    // Print the winner
    printf("Winner: %s\n", winner);
}

// Main function
int main() {
    // Add some candidates to the election
    addCandidate("Alice");
    addCandidate("Bob");
    addCandidate("Carol");

    // Add some voters to the election
    addVoter("John");
    addVoter("Mary");
    addVoter("Tom");

    // Cast some votes
    castVote("John", "Alice");
    castVote("Mary", "Bob");
    castVote("Tom", "Carol");

    // Print the election results
    printResults();

    return 0;
}