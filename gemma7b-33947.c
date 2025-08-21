//Gemma-7B DATASET v1.0 Category: Electronic Voting System ; Style: scalable
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_CANDIDATES 5

typedef struct Candidate {
  char name[20];
  int votes;
} Candidate;

Candidate candidates[MAX_CANDIDATES];

void addCandidate(char *name) {
  for (int i = 0; i < MAX_CANDIDATES; i++) {
    if (candidates[i].name == NULL) {
      strcpy(candidates[i].name, name);
      candidates[i].votes = 0;
      return;
    }
  }
  printf("Error: maximum number of candidates reached.\n");
}

void vote(char *candidate) {
  for (int i = 0; i < MAX_CANDIDATES; i++) {
    if (strcmp(candidates[i].name, candidate) == 0) {
      candidates[i].votes++;
      return;
    }
  }
  printf("Error: candidate not found.\n");
}

void showResults() {
  printf("Election Results:\n");
  for (int i = 0; i < MAX_CANDIDATES; i++) {
    if (candidates[i].name != NULL) {
      printf("%s: %d votes\n", candidates[i].name, candidates[i].votes);
    }
  }
  printf("------------------------\n");
  int winner = -1;
  for (int i = 0; i < MAX_CANDIDATES; i++) {
    if (candidates[i].votes > winner) {
      winner = i;
    }
  }
  if (winner != -1) {
    printf("Winner: %s\n", candidates[winner].name);
  } else {
    printf("No winner.\n");
  }
}

int main() {
  addCandidate("John Doe");
  addCandidate("Jane Doe");
  addCandidate("Peter Pan");
  addCandidate("Mary Poppins");
  addCandidate("Captain Hook");

  vote("John Doe");
  vote("Jane Doe");
  vote("Peter Pan");
  vote("Mary Poppins");

  showResults();

  return 0;
}