//Gemma-7B DATASET v1.0 Category: Electronic Voting System ; Style: immersive
#include <stdio.h>
#include <stdlib.h>

// Define the number of voters
#define NUM_VOTERS 10

// Define the list of voters
char voters[NUM_VOTERS][20];

// Define the list of candidates
char candidates[5][20];

// Define the votes cast
int votes[NUM_VOTERS][5];

// Function to add a voter
void addVoter(char *name) {
  for (int i = 0; i < NUM_VOTERS; i++) {
    if (voters[i][0] == '\0') {
      strcpy(voters[i], name);
      return;
    }
  }

  printf("Error: Voter list is full.\n");
}

// Function to add a candidate
void addCandidate(char *name) {
  for (int i = 0; i < 5; i++) {
    if (candidates[i][0] == '\0') {
      strcpy(candidates[i], name);
      return;
    }
  }

  printf("Error: Candidate list is full.\n");
}

// Function to cast a vote
void castVote(char *voter, char *candidate) {
  for (int i = 0; i < NUM_VOTERS; i++) {
    if (strcmp(voters[i], voter) == 0) {
      for (int j = 0; j < 5; j++) {
        if (strcmp(candidates[j], candidate) == 0) {
          votes[i][j]++;
          return;
        }
      }
    }
  }

  printf("Error: Invalid vote.\n");
}

// Function to display the results
void displayResults() {
  for (int i = 0; i < 5; i++) {
    printf("%s: %d votes\n", candidates[i], votes[0][i]);
  }
}

int main() {
  // Add voters
  addVoter("John Doe");
  addVoter("Jane Doe");
  addVoter("Bill Smith");

  // Add candidates
  addCandidate("Alice Brown");
  addCandidate("Bob Green");
  addCandidate("Charlie White");
  addCandidate("Dave Johnson");
  addCandidate("Eve Jones");

  // Cast votes
  castVote("John Doe", "Alice Brown");
  castVote("Jane Doe", "Bob Green");
  castVote("Bill Smith", "Charlie White");

  // Display results
  displayResults();

  return 0;
}