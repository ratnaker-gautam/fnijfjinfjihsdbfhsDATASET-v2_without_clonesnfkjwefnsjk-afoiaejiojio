//Gemma-7B DATASET v1.0 Category: Electronic Voting System ; Style: medieval
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_CANDIDATES 10
#define MAX_VOTES 100

typedef struct Candidate {
  char name[50];
  int votes;
} Candidate;

Candidate candidates[MAX_CANDIDATES];

void vote(char candidate) {
  for (int i = 0; i < MAX_CANDIDATES; i++) {
    if (strcmp(candidates[i].name, candidate) == 0) {
      candidates[i].votes++;
    }
  }
}

int main() {
  int i, j, vote_count = 0, total_votes = 0;
  char vote_choice;

  // Initialize candidates
  for (i = 0; i < MAX_CANDIDATES; i++) {
    candidates[i].votes = 0;
  }

  // Get vote count
  printf("Enter the number of votes: ");
  scanf("%d", &vote_count);

  // Cast votes
  for (j = 0; j < vote_count; j++) {
    printf("Enter the candidate's name: ");
    scanf("%c", &vote_choice);
    vote(vote_choice);
  }

  // Calculate total votes
  for (i = 0; i < MAX_CANDIDATES; i++) {
    total_votes += candidates[i].votes;
  }

  // Print results
  printf("Total votes: %d\n", total_votes);
  printf("Winner: %s\n", candidates[0].name);

  return 0;
}