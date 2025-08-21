//GEMINI-pro DATASET v1.0 Category: Electronic Voting System ; Style: real-life
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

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
  int voted;
} Voter;

// Declare the arrays to store the candidates and voters
Candidate candidates[MAX_CANDIDATES];
Voter voters[MAX_VOTERS];

// Declare the function prototypes
void addCandidate(char *name);
void addVoter(char *name);
void vote(char *voterName, char *candidateName);
void printResults();

// Main function
int main() {
  // Initialize the candidates and voters arrays
  for (int i = 0; i < MAX_CANDIDATES; i++) {
    candidates[i].votes = 0;
  }
  for (int i = 0; i < MAX_VOTERS; i++) {
    voters[i].voted = 0;
  }

  // Add some candidates
  addCandidate("John Doe");
  addCandidate("Jane Doe");
  addCandidate("Bob Smith");

  // Add some voters
  addVoter("Alice");
  addVoter("Bob");
  addVoter("Carol");

  // Simulate voting
  vote("Alice", "John Doe");
  vote("Bob", "Jane Doe");
  vote("Carol", "Bob Smith");

  // Print the results
  printResults();

  return 0;
}

// Function to add a candidate to the array
void addCandidate(char *name) {
  for (int i = 0; i < MAX_CANDIDATES; i++) {
    if (candidates[i].votes == 0) {
      strcpy(candidates[i].name, name);
      break;
    }
  }
}

// Function to add a voter to the array
void addVoter(char *name) {
  for (int i = 0; i < MAX_VOTERS; i++) {
    if (voters[i].voted == 0) {
      strcpy(voters[i].name, name);
      break;
    }
  }
}

// Function to cast a vote
void vote(char *voterName, char *candidateName) {
  for (int i = 0; i < MAX_CANDIDATES; i++) {
    if (strcmp(candidates[i].name, candidateName) == 0) {
      candidates[i].votes++;
      break;
    }
  }
  for (int i = 0; i < MAX_VOTERS; i++) {
    if (strcmp(voters[i].name, voterName) == 0) {
      voters[i].voted = 1;
      break;
    }
  }
}

// Function to print the results
void printResults() {
  printf("Election Results:\n");
  for (int i = 0; i < MAX_CANDIDATES; i++) {
    if (candidates[i].votes > 0) {
      printf("%s: %d votes\n", candidates[i].name, candidates[i].votes);
    }
  }
}