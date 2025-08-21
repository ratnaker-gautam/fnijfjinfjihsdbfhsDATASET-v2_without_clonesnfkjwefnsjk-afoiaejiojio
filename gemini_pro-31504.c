//GEMINI-pro DATASET v1.0 Category: Electronic Voting System ; Style: visionary
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

// Constants
#define MAX_CANDIDATES 10
#define MAX_VOTERS 100
#define MIN_AGE 18

// Data structures
typedef struct {
    char name[50];
    int age;
} Voter;

typedef struct {
    char name[50];
    int voteCount;
} Candidate;

// Functions
int addVoter(Voter *voters, int *numVoters, char *name, int age);
int addCandidate(Candidate *candidates, int *numCandidates, char *name);
int castVote(Candidate *candidates, int *numCandidates, char *name);
void printResults(Candidate *candidates, int numCandidates);

// Main function
int main() {
    // Initialize variables
    Voter voters[MAX_VOTERS];
    int numVoters = 0;
    Candidate candidates[MAX_CANDIDATES];
    int numCandidates = 0;

    // Add voters
    addVoter(voters, &numVoters, "John", 25);
    addVoter(voters, &numVoters, "Mary", 30);
    addVoter(voters, &numVoters, "Bob", 20);

    // Add candidates
    addCandidate(candidates, &numCandidates, "Alice");
    addCandidate(candidates, &numCandidates, "Bob");
    addCandidate(candidates, &numCandidates, "Charlie");

    // Cast votes
    castVote(candidates, &numCandidates, "Alice");
    castVote(candidates, &numCandidates, "Bob");
    castVote(candidates, &numCandidates, "Charlie");

    // Print results
    printResults(candidates, numCandidates);

    return 0;
}

// Function to add a voter
int addVoter(Voter *voters, int *numVoters, char *name, int age) {
    if (*numVoters >= MAX_VOTERS) {
        return -1;  // Error: Too many voters
    }

    if (age < MIN_AGE) {
        return -2;  // Error: Voter is too young
    }

    strcpy(voters[*numVoters].name, name);
    voters[*numVoters].age = age;
    (*numVoters)++;

    return 0;  // Success
}

// Function to add a candidate
int addCandidate(Candidate *candidates, int *numCandidates, char *name) {
    if (*numCandidates >= MAX_CANDIDATES) {
        return -1;  // Error: Too many candidates
    }

    strcpy(candidates[*numCandidates].name, name);
    candidates[*numCandidates].voteCount = 0;
    (*numCandidates)++;

    return 0;  // Success
}

// Function to cast a vote
int castVote(Candidate *candidates, int *numCandidates, char *name) {
    for (int i = 0; i < *numCandidates; i++) {
        if (strcmp(candidates[i].name, name) == 0) {
            candidates[i].voteCount++;
            return 0;  // Success
        }
    }

    return -1;  // Error: Candidate not found
}

// Function to print results
void printResults(Candidate *candidates, int numCandidates) {
    printf("Election Results:\n");
    for (int i = 0; i < numCandidates; i++) {
        printf("%s: %d votes\n", candidates[i].name, candidates[i].voteCount);
    }
}