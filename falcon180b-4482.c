//Falcon-180B DATASET v1.0 Category: Electronic Voting System ; Style: all-encompassing
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_CANDIDATES 10
#define MAX_VOTERS 1000

// Structure for a candidate
typedef struct {
    char name[50];
    int votes;
} Candidate;

// Structure for a voter
typedef struct {
    int voterID;
    char password[20];
} Voter;

// Array of candidates
Candidate candidates[MAX_CANDIDATES];
int numCandidates = 0;

// Array of voters
Voter voters[MAX_VOTERS];
int numVoters = 0;

// Function to add a candidate
void addCandidate(char* name) {
    if (numCandidates >= MAX_CANDIDATES) {
        printf("Error: Maximum number of candidates reached.\n");
        return;
    }
    strcpy(candidates[numCandidates].name, name);
    candidates[numCandidates].votes = 0;
    numCandidates++;
}

// Function to add a voter
void addVoter(int voterID, char* password) {
    if (numVoters >= MAX_VOTERS) {
        printf("Error: Maximum number of voters reached.\n");
        return;
    }
    voters[numVoters].voterID = voterID;
    strcpy(voters[numVoters].password, password);
    numVoters++;
}

// Function to authenticate a voter
int authenticateVoter(int voterID, char* password) {
    for (int i = 0; i < numVoters; i++) {
        if (voters[i].voterID == voterID && strcmp(voters[i].password, password) == 0) {
            return i;
        }
    }
    return -1;
}

// Function to cast a vote
void castVote(int voterID, int candidateIndex) {
    int voterIndex = authenticateVoter(voterID, "");
    if (voterIndex == -1) {
        printf("Error: Invalid credentials.\n");
        return;
    }
    candidates[candidateIndex].votes++;
}

// Function to display the current results
void displayResults() {
    printf("Candidate\tVotes\n");
    for (int i = 0; i < numCandidates; i++) {
        printf("%s\t%d\n", candidates[i].name, candidates[i].votes);
    }
}

int main() {
    // Add candidates
    addCandidate("John Doe");
    addCandidate("Jane Smith");

    // Add voters
    addVoter(1, "password1");
    addVoter(2, "password2");

    // Cast votes
    castVote(1, 0);
    castVote(2, 1);

    // Display results
    displayResults();

    return 0;
}