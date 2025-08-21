//Gemma-7B DATASET v1.0 Category: Electronic Voting System ; Style: relaxed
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

  // Error: candidate not found
  printf("Error: Candidate not found.\n");
}

int main() {
  initCandidates();

  // Add votes
  addVote("John Doe");
  addVote("Jane Doe");
  addVote("Bill Smith");
  addVote("Mary Johnson");

  // Print results
  for (int i = 0; i < MAX_CANDIDATES; i++) {
    printf("%s: %d votes\n", candidates[i].name, candidates[i].votes);
  }

  // Find winner
  Candidate winner = candidates[0];
  for (int i = 1; i < MAX_CANDIDATES; i++) {
    if (candidates[i].votes > winner.votes) {
      winner = candidates[i];
    }
  }

  printf("Winner: %s\n", winner.name);

  return 0;
}