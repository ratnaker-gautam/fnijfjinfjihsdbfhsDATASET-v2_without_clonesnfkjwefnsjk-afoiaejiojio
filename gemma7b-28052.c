//Gemma-7B DATASET v1.0 Category: Electronic Voting System ; Style: configurable
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_CANDIDATES 10
#define MAX_VOTES 100

typedef struct Candidate {
  char name[20];
  int votes;
} Candidate;

void vote(Candidate *candidates, int *votes) {
  char voter_choice[20];
  printf("Enter the name of the candidate you want to vote for: ");
  scanf("%s", voter_choice);

  for (int i = 0; i < MAX_CANDIDATES; i++) {
    if (strcmp(candidates[i].name, voter_choice) == 0) {
      candidates[i].votes++;
      *votes++;
      printf("Thank you for voting!\n");
      break;
    }
  }

  if (strcmp(voter_choice, "Invalid") == 0) {
    printf("Invalid vote. Please try again.\n");
  }
}

int main() {
  Candidate candidates[MAX_CANDIDATES];
  int votes = 0;

  // Initialize candidates
  for (int i = 0; i < MAX_CANDIDATES; i++) {
    candidates[i].name[0] = '\0';
    candidates[i].votes = 0;
  }

  // Vote loop
  while (votes < MAX_VOTES) {
    vote(candidates, &votes);
  }

  // Print results
  printf("Election Results:\n");
  for (int i = 0; i < MAX_CANDIDATES; i++) {
    printf("%s: %d votes\n", candidates[i].name, candidates[i].votes);
  }

  return 0;
}