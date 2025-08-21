//Gemma-7B DATASET v1.0 Category: Electronic Voting System ; Style: Ken Thompson
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_CANDIDATES 10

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

  printf("Error: too many candidates.\n");
  exit(1);
}

void vote(char *candidate) {
  for (int i = 0; i < MAX_CANDIDATES; i++) {
    if (strcmp(candidates[i].name, candidate) == 0) {
      candidates[i].votes++;
      return;
    }
  }

  printf("Error: invalid candidate.\n");
  exit(1);
}

int main() {
  addCandidate("John Doe");
  addCandidate("Jane Doe");
  addCandidate("Bob Smith");

  vote("John Doe");
  vote("Jane Doe");
  vote("Bob Smith");

  for (int i = 0; i < MAX_CANDIDATES; i++) {
    printf("%s: %d votes\n", candidates[i].name, candidates[i].votes);
  }

  return 0;
}