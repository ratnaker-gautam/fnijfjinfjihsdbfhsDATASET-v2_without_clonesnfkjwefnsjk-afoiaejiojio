//Code Llama-13B DATASET v1.0 Category: Electronic Voting System ; Style: funny
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define MAX_CANDIDATES 10

typedef struct {
  char name[256];
  int votes;
} Candidate;

void print_candidates(Candidate* candidates, int num_candidates) {
  printf("Candidates:\n");
  for (int i = 0; i < num_candidates; i++) {
    printf("%s\n", candidates[i].name);
  }
}

void print_votes(Candidate* candidates, int num_candidates) {
  printf("Votes:\n");
  for (int i = 0; i < num_candidates; i++) {
    printf("%s: %d\n", candidates[i].name, candidates[i].votes);
  }
}

int main() {
  srand(time(NULL));

  Candidate candidates[MAX_CANDIDATES] = {
    { "Alice", 0 },
    { "Bob", 0 },
    { "Charlie", 0 },
    { "David", 0 },
    { "Eve", 0 },
    { "Frank", 0 },
    { "Grace", 0 },
    { "Helen", 0 },
    { "Ivy", 0 },
    { "Jessica", 0 },
  };

  int num_candidates = sizeof(candidates) / sizeof(Candidate);

  print_candidates(candidates, num_candidates);

  for (int i = 0; i < 100; i++) {
    int candidate_index = rand() % num_candidates;
    candidates[candidate_index].votes++;
  }

  print_votes(candidates, num_candidates);

  return 0;
}