//Gemma-7B DATASET v1.0 Category: Electronic Voting System ; Style: surprised
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <time.h>

#define MAX_CANDIDATES 10
#define MAX_VOTES 1000

typedef struct Candidate {
  char name[20];
  int votes;
} Candidate;

Candidate candidates[MAX_CANDIDATES];

void vote(Candidate *candidate) {
  candidate->votes++;
}

int main() {
  int i, j, vote_count, candidate_count = 0;
  char vote_choice;
  time_t t;

  srand(time(NULL));

  // Create candidates
  for (i = 0; i < MAX_CANDIDATES; i++) {
    candidates[i].name[0] = 'a' + i;
    candidates[i].votes = 0;
  }

  // Vote counting loop
  while (vote_count < MAX_VOTES) {
    // Get the current time
    t = time(NULL);

    // Simulate a vote
    vote_choice = 'a' + rand() % MAX_CANDIDATES;
    vote(&candidates[vote_choice - 'a']);

    // Increment vote count
    vote_count++;

    // Print the time of the vote
    printf("Vote cast at %s\n", ctime(&t));
  }

  // Print the winner
  for (i = 0; i < MAX_CANDIDATES; i++) {
    if (candidates[i].votes > candidates[0].votes) {
      printf("Winner: %s\n", candidates[i].name);
      break;
    }
  }

  return 0;
}