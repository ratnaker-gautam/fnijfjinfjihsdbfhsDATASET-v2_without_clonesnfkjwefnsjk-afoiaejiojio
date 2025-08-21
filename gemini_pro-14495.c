//GEMINI-pro DATASET v1.0 Category: Electronic Voting System ; Style: Donald Knuth
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

/* Structure to store candidate data */
typedef struct candidate {
  char name[50];
  int votes;
} candidate;

/* Structure to store election data */
typedef struct election {
  int num_candidates;
  candidate *candidates;
} election;

/* Function to create a new election */
election *new_election(int num_candidates) {
  election *e = malloc(sizeof(election));
  if (e == NULL) {
    return NULL;
  }
  e->num_candidates = num_candidates;
  e->candidates = malloc(sizeof(candidate) * num_candidates);
  if (e->candidates == NULL) {
    free(e);
    return NULL;
  }
  return e;
}

/* Function to free an election */
void free_election(election *e) {
  if (e == NULL) {
    return;
  }
  if (e->candidates != NULL) {
    free(e->candidates);
  }
  free(e);
}

/* Function to vote for a candidate */
void vote(election *e, int candidate_index) {
  if (e == NULL || candidate_index < 0 || candidate_index >= e->num_candidates) {
    return;
  }
  e->candidates[candidate_index].votes++;
}

/* Function to get the winner of an election */
int get_winner(election *e) {
  if (e == NULL) {
    return -1;
  }
  int winner_index = 0;
  for (int i = 1; i < e->num_candidates; i++) {
    if (e->candidates[i].votes > e->candidates[winner_index].votes) {
      winner_index = i;
    }
  }
  return winner_index;
}

/* Function to print the results of an election */
void print_results(election *e) {
  if (e == NULL) {
    return;
  }
  printf("Election Results:\n");
  for (int i = 0; i < e->num_candidates; i++) {
    printf("%s: %d votes\n", e->candidates[i].name, e->candidates[i].votes);
  }
  int winner_index = get_winner(e);
  printf("Winner: %s\n", e->candidates[winner_index].name);
}

int main() {
  // Let's start an election with 4 candidates
  election *e = new_election(4);


  if (e == NULL) {
    printf("Failed to create election!\n");
    return EXIT_FAILURE;
  }

  // Let's add some candidates
  strcpy(e->candidates[0].name, "Donald Knuth");
  strcpy(e->candidates[1].name, "Edsger Dijkstra");
  strcpy(e->candidates[2].name, "Grace Hopper");
  strcpy(e->candidates[3].name, "Alan Turing");

  // Now let's cast some votes
  vote(e, 0); // Vote for Donald Knuth
  vote(e, 1); // Vote for Edsger Dijkstra
  vote(e, 2); // Vote for Grace Hopper
  vote(e, 3); // Vote for Alan Turing

  // Time to find the winner
  print_results(e);

  // Don't forget to clean up
  free_election(e);

  return EXIT_SUCCESS;
}