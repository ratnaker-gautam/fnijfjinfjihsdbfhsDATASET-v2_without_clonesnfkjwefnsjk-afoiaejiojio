//Gemma-7B DATASET v1.0 Category: Electronic Voting System ; Style: post-apocalyptic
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

Candidate candidates[MAX_CANDIDATES];

void initializeCandidates() {
  for (int i = 0; i < MAX_CANDIDATES; i++) {
    candidates[i].name[0] = '\0';
    candidates[i].votes = 0;
  }
}

void vote(char candidateName) {
  for (int i = 0; i < MAX_CANDIDATES; i++) {
    if (strcmp(candidates[i].name, candidateName) == 0) {
      candidates[i].votes++;
    }
  }
}

void displayResults() {
  int maxVotes = 0;
  for (int i = 0; i < MAX_CANDIDATES; i++) {
    if (candidates[i].votes > maxVotes) {
      maxVotes = candidates[i].votes;
    }
  }

  printf("Elected Candidate: ");
  for (int i = 0; i < MAX_CANDIDATES; i++) {
    if (candidates[i].votes == maxVotes) {
      printf("%s\n", candidates[i].name);
    }
  }

  printf("Total Votes: %d\n", candidates[0].votes);
}

int main() {
  initializeCandidates();

  // Simulate some votes
  vote("John Doe");
  vote("Jane Doe");
  vote("Bob Smith");
  vote("Alice White");

  displayResults();

  return 0;
}