//GEMINI-pro DATASET v1.0 Category: Electronic Voting System ; Style: Ken Thompson
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_CANDIDATES 10
#define MAX_VOTERS 100

struct candidate {
  char name[20];
  int votes;
};

struct voter {
  char name[20];
  int has_voted;
};

struct election {
  struct candidate candidates[MAX_CANDIDATES];
  struct voter voters[MAX_VOTERS];
  int num_candidates;
  int num_voters;
};

void init_election(struct election *election) {
  election->num_candidates = 0;
  election->num_voters = 0;
}

void add_candidate(struct election *election, char *name) {
  if (election->num_candidates >= MAX_CANDIDATES) {
    fprintf(stderr, "Error: too many candidates.\n");
    return;
  }

  strcpy(election->candidates[election->num_candidates].name, name);
  election->candidates[election->num_candidates].votes = 0;
  election->num_candidates++;
}

void add_voter(struct election *election, char *name) {
  if (election->num_voters >= MAX_VOTERS) {
    fprintf(stderr, "Error: too many voters.\n");
    return;
  }

  strcpy(election->voters[election->num_voters].name, name);
  election->voters[election->num_voters].has_voted = 0;
  election->num_voters++;
}

void vote(struct election *election, char *voter_name, char *candidate_name) {
  int i, j;

  for (i = 0; i < election->num_voters; i++) {
    if (strcmp(election->voters[i].name, voter_name) == 0) {
      if (election->voters[i].has_voted) {
        fprintf(stderr, "Error: %s has already voted.\n", voter_name);
        return;
      }

      election->voters[i].has_voted = 1;

      for (j = 0; j < election->num_candidates; j++) {
        if (strcmp(election->candidates[j].name, candidate_name) == 0) {
          election->candidates[j].votes++;
          return;
        }
      }

      fprintf(stderr, "Error: %s is not a valid candidate.\n", candidate_name);
      return;
    }
  }

  fprintf(stderr, "Error: %s is not a registered voter.\n", voter_name);
}

void print_results(struct election *election) {
  int i;

  for (i = 0; i < election->num_candidates; i++) {
    printf("%s: %d votes\n", election->candidates[i].name, election->candidates[i].votes);
  }
}

int main() {
  struct election election;

  init_election(&election);

  add_candidate(&election, "Alice");
  add_candidate(&election, "Bob");
  add_candidate(&election, "Charlie");

  add_voter(&election, "John");
  add_voter(&election, "Mary");
  add_voter(&election, "Bill");

  vote(&election, "John", "Alice");
  vote(&election, "Mary", "Bob");
  vote(&election, "Bill", "Charlie");

  print_results(&election);

  return 0;
}