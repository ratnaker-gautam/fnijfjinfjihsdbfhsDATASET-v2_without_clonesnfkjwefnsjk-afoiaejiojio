//Gemma-7B DATASET v1.0 Category: Electronic Voting System ; Style: sophisticated
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <time.h>

#define MAX_CANDIDATES 5
#define MAX_VOTES 100

typedef struct Candidate {
  char name[20];
  int votes;
} Candidate;

void vote(Candidate *candidates, int candidate_index) {
  candidates[candidate_index].votes++;
}

int main() {
  Candidate candidates[MAX_CANDIDATES] = {
    {"John Doe", 0},
    {"Jane Doe", 0},
    {"Bob Smith", 0},
    {"Alice Johnson", 0},
    {"Tom Anderson", 0}
  };

  int votes[MAX_VOTES] = {0};

  // Simulate voting
  vote(candidates, 0);
  vote(candidates, 2);
  vote(candidates, 1);
  vote(candidates, 0);

  // Print results
  for (int i = 0; i < MAX_CANDIDATES; i++) {
    printf("%s has received %d votes.\n", candidates[i].name, candidates[i].votes);
  }

  // Calculate winner
  int winner_index = 0;
  for (int i = 0; i < MAX_CANDIDATES; i++) {
    if (candidates[i].votes > votes[winner_index]) {
      winner_index = i;
    }
  }

  // Announce winner
  printf("The winner is: %s\n", candidates[winner_index].name);

  return 0;
}