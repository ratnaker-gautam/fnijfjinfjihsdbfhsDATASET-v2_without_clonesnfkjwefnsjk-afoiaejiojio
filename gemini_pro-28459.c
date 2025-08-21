//GEMINI-pro DATASET v1.0 Category: Electronic Voting System ; Style: shape shifting
// C Electronic Voting System

// Include necessary libraries
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

// Define the maximum number of candidates and voters
#define MAX_CANDIDATES 10
#define MAX_VOTERS 1000

// Structure to represent a candidate
typedef struct Candidate {
  char name[50];
  int votes;
} Candidate;

// Structure to represent a voter
typedef struct Voter {
  int id;
  int hasVoted;
} Voter;

// Array of candidates
Candidate candidates[MAX_CANDIDATES];

// Array of voters
Voter voters[MAX_VOTERS];

// Global variables
int numCandidates = 0;
int numVoters = 0;
int currentVoterId = 0;

// Function to add a candidate
void addCandidate(char *name) {
  strcpy(candidates[numCandidates].name, name);
  candidates[numCandidates].votes = 0;
  numCandidates++;
}

// Function to add a voter
void addVoter(int id) {
  voters[numVoters].id = id;
  voters[numVoters].hasVoted = 0;
  numVoters++;
}

// Function to vote for a candidate
void vote(int candidateId) {
  if (candidateId >= numCandidates || candidateId < 0) {
    printf("Invalid candidate ID.\n");
    return;
  }

  if (voters[currentVoterId].hasVoted) {
    printf("You have already voted.\n");
    return;
  }

  candidates[candidateId].votes++;
  voters[currentVoterId].hasVoted = 1;

  printf("Vote cast successfully.\n");
}

// Function to print the results
void printResults() {
  printf("Election Results:\n");

  for (int i = 0; i < numCandidates; i++) {
    printf("%s: %d votes\n", candidates[i].name, candidates[i].votes);
  }

  printf("Total number of voters: %d\n", numVoters);
}

// Main function
int main() {
  // Add candidates
  addCandidate("John Doe");
  addCandidate("Jane Smith");
  addCandidate("Bob Jones");

  // Add voters
  addVoter(1);
  addVoter(2);
  addVoter(3);
  addVoter(4);
  addVoter(5);

  // Set the current voter ID
  currentVoterId = 1;

  // Cast some votes
  vote(0);
  vote(1);
  vote(2);
  vote(1);
  vote(0);

  // Print the results
  printResults();

  return 0;
}