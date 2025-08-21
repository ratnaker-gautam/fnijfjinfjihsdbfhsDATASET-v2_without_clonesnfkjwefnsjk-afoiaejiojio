//GEMINI-pro DATASET v1.0 Category: Electronic Voting System ; Style: systematic
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

// Define the maximum number of candidates and voters
#define MAX_CANDIDATES 10
#define MAX_VOTERS 100

// Define the data structure for a candidate
typedef struct {
  char name[50];
  int votes;
} Candidate;

// Define the data structure for a voter
typedef struct {
  char name[50];
  int hasVoted;
} Voter;

// Declare the arrays of candidates and voters
Candidate candidates[MAX_CANDIDATES];
Voter voters[MAX_VOTERS];

// Declare the number of candidates and voters
int numCandidates;
int numVoters;

// Declare the current voter
int currentVoter;

// Function to initialize the election
void initializeElection() {
  // Set the number of candidates and voters to 0
  numCandidates = 0;
  numVoters = 0;

  // Set the current voter to -1
  currentVoter = -1;
}

// Function to add a candidate to the election
void addCandidate(char* name) {
  // Check if the maximum number of candidates has been reached
  if (numCandidates >= MAX_CANDIDATES) {
    printf("Error: Maximum number of candidates reached.\n");
    return;
  }

  // Copy the candidate's name into the array of candidates
  strcpy(candidates[numCandidates].name, name);

  // Set the candidate's votes to 0
  candidates[numCandidates].votes = 0;

  // Increment the number of candidates
  numCandidates++;
}

// Function to add a voter to the election
void addVoter(char* name) {
  // Check if the maximum number of voters has been reached
  if (numVoters >= MAX_VOTERS) {
    printf("Error: Maximum number of voters reached.\n");
    return;
  }

  // Copy the voter's name into the array of voters
  strcpy(voters[numVoters].name, name);

  // Set the voter's hasVoted flag to 0
  voters[numVoters].hasVoted = 0;

  // Increment the number of voters
  numVoters++;
}

// Function to start the voting process
void startVoting() {
  // Set the current voter to 0
  currentVoter = 0;
}

// Function to cast a vote for a candidate
void castVote(int candidateIndex) {
  // Check if the current voter has already voted
  if (voters[currentVoter].hasVoted) {
    printf("Error: Voter has already voted.\n");
    return;
  }

  // Check if the candidate index is valid
  if (candidateIndex < 0 || candidateIndex >= numCandidates) {
    printf("Error: Invalid candidate index.\n");
    return;
  }

  // Increment the candidate's votes
  candidates[candidateIndex].votes++;

  // Set the voter's hasVoted flag to 1
  voters[currentVoter].hasVoted = 1;

  // Increment the current voter
  currentVoter++;
}

// Function to end the voting process
void endVoting() {
  // Set the current voter to -1
  currentVoter = -1;
}

// Function to print the election results
void printResults() {
  // Print the header
  printf("Election Results:\n");

  // Print the candidates' names and votes
  for (int i = 0; i < numCandidates; i++) {
    printf("%s: %d votes\n", candidates[i].name, candidates[i].votes);
  }

  // Print the winner
  int maxVotes = 0;
  int winnerIndex = -1;
  for (int i = 0; i < numCandidates; i++) {
    if (candidates[i].votes > maxVotes) {
      maxVotes = candidates[i].votes;
      winnerIndex = i;
    }
  }

  if (winnerIndex != -1) {
    printf("The winner is: %s\n", candidates[winnerIndex].name);
  } else {
    printf("There is no winner.\n");
  }
}

// Main function
int main() {
  // Initialize the election
  initializeElection();

  // Add some candidates to the election
  addCandidate("John Doe");
  addCandidate("Jane Doe");
  addCandidate("Bob Smith");

  // Add some voters to the election
  addVoter("Alice");
  addVoter("Bob");
  addVoter("Carol");

  // Start the voting process
  startVoting();

  // Cast some votes
  castVote(0);
  castVote(1);
  castVote(2);

  // End the voting process
  endVoting();

  // Print the election results
  printResults();

  return 0;
}