//GEMINI-pro DATASET v1.0 Category: Electronic Voting System ; Style: Dennis Ritchie
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_CANDIDATES 10
#define MAX_VOTERS 100

typedef struct candidate {
  char *name;
  int votes;
} candidate;

typedef struct voter {
  char *name;
  int voted;
} voter;

candidate candidates[MAX_CANDIDATES];
voter voters[MAX_VOTERS];

int num_candidates;
int num_voters;

void init_candidates() {
  num_candidates = 0;
}

void add_candidate(char *name) {
  if (num_candidates >= MAX_CANDIDATES) {
    printf("Too many candidates!\n");
    return;
  }

  candidates[num_candidates].name = strdup(name);
  candidates[num_candidates].votes = 0;

  num_candidates++;
}

void init_voters() {
  num_voters = 0;
}

void add_voter(char *name) {
  if (num_voters >= MAX_VOTERS) {
    printf("Too many voters!\n");
    return;
  }

  voters[num_voters].name = strdup(name);
  voters[num_voters].voted = 0;

  num_voters++;
}

int vote(char *voter_name, char *candidate_name) {
  int i, j;

  for (i = 0; i < num_voters; i++) {
    if (strcmp(voters[i].name, voter_name) == 0) {
      if (voters[i].voted) {
        printf("Voter %s has already voted!\n", voter_name);
        return -1;
      }

      for (j = 0; j < num_candidates; j++) {
        if (strcmp(candidates[j].name, candidate_name) == 0) {
          candidates[j].votes++;
          voters[i].voted = 1;
          return 0;
        }
      }

      printf("Invalid candidate name: %s\n", candidate_name);
      return -1;
    }
  }

  printf("Invalid voter name: %s\n", voter_name);
  return -1;
}

void print_results() {
  int i;

  printf("Election results:\n");

  for (i = 0; i < num_candidates; i++) {
    printf("%s: %d votes\n", candidates[i].name, candidates[i].votes);
  }
}

int main() {
  int i, j;
  char input[100];

  init_candidates();
  add_candidate("Alice");
  add_candidate("Bob");
  add_candidate("Charlie");

  init_voters();
  add_voter("John");
  add_voter("Mary");
  add_voter("Peter");

  while (1) {
    printf("Enter voter name: ");
    gets(input);

    if (strlen(input) == 0) {
      break;
    }

    printf("Enter candidate name: ");
    gets(input);

    if (strlen(input) == 0) {
      break;
    }

    if (vote(input, input)) {
      printf("Vote failed!\n");
    }
  }

  print_results();

  return 0;
}