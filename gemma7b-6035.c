//Gemma-7B DATASET v1.0 Category: Electronic Voting System ; Style: retro
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_CANDIDATES 5

typedef struct Candidate {
  char name[20];
  int votes;
} Candidate;

Candidate candidates[MAX_CANDIDATES];

void initCandidates() {
  for (int i = 0; i < MAX_CANDIDATES; i++) {
    candidates[i].name[0] = '\0';
    candidates[i].votes = 0;
  }
}

void addVote(char *candidateName) {
  for (int i = 0; i < MAX_CANDIDATES; i++) {
    if (strcmp(candidates[i].name, candidateName) == 0) {
      candidates[i].votes++;
      return;
    }
  }

  printf("Error: Candidate not found.\n");
}

void displayResults() {
  printf("Election Results:\n");
  for (int i = 0; i < MAX_CANDIDATES; i++) {
    if (candidates[i].name[0] != '\0') {
      printf("%s: %d votes\n", candidates[i].name, candidates[i].votes);
    }
  }

  int winnerVotes = candidates[0].votes;
  for (int i = 1; i < MAX_CANDIDATES; i++) {
    if (candidates[i].votes > winnerVotes) {
      winnerVotes = candidates[i].votes;
    }
  }

  printf("Winner: %s\n", candidates[0].name);
}

int main() {
  initCandidates();

  // Add votes
  addVote("John Doe");
  addVote("Jane Doe");
  addVote("Bill Smith");
  addVote("Alice Johnson");

  // Display results
  displayResults();

  return 0;
}