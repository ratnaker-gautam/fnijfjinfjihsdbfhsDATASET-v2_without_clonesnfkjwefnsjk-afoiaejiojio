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
    if (candidates[i].name[0] == '\0') {
      strcpy(candidates[i].name, name);
      candidates[i].votes = 0;
      return;
    }
  }

  printf("Error: Maximum number of candidates exceeded.\n");
}

void vote(char *candidate) {
  for (int i = 0; i < MAX_CANDIDATES; i++) {
    if (strcmp(candidates[i].name, candidate) == 0) {
      candidates[i].votes++;
      return;
    }
  }

  printf("Error: Candidate not found.\n");
}

void showResults() {
  printf("Results:\n");
  for (int i = 0; i < MAX_CANDIDATES; i++) {
    printf("%s: %d votes\n", candidates[i].name, candidates[i].votes);
  }

  int winner = -1;
  for (int i = 0; i < MAX_CANDIDATES; i++) {
    if (winner == -1 || candidates[i].votes > candidates[winner].votes) {
      winner = i;
    }
  }

  printf("Winner: %s\n", candidates[winner].name);
}

int main() {
  addCandidate("John Doe");
  addCandidate("Jane Doe");
  addCandidate("Peter Pan");
  addCandidate("Mary Poppins");
  addCandidate("The Wizard of Oz");

  vote("John Doe");
  vote("Jane Doe");
  vote("Peter Pan");
  vote("Mary Poppins");

  showResults();

  return 0;
}