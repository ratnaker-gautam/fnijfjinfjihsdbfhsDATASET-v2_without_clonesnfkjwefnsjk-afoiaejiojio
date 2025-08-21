//Gemma-7B DATASET v1.0 Category: Electronic Voting System ; Style: Linus Torvalds
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>

#define NUM_CANDIDATES 5
#define NUM_VOTES 100

typedef struct Voter {
  char name[20];
  int vote;
} Voter;

void vote(Voter *v, int candidate) {
  if (v->vote != -1) {
    return;
  }
  v->vote = candidate;
}

int main() {
  Voter voters[NUM_VOTES];
  int i;

  // Initialize voters
  for (i = 0; i < NUM_VOTES; i++) {
    voters[i].name[0] = '\0';
    voters[i].vote = -1;
  }

  // Get voter information
  for (i = 0; i < NUM_VOTES; i++) {
    printf("Enter your name: ");
    scanf("%s", voters[i].name);
  }

  // Get voter vote
  for (i = 0; i < NUM_VOTES; i++) {
    printf("Enter your vote (0-4): ");
    scanf("%d", &voters[i].vote);
  }

  // Print results
  int candidate_votes[NUM_CANDIDATES];
  for (i = 0; i < NUM_CANDIDATES; i++) {
    candidate_votes[i] = 0;
  }
  for (i = 0; i < NUM_VOTES; i++) {
    candidate_votes[voters[i].vote]++;
  }
  for (i = 0; i < NUM_CANDIDATES; i++) {
    printf("Candidate %d: %d votes\n", i, candidate_votes[i]);
  }

  return 0;
}