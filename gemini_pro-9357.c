//GEMINI-pro DATASET v1.0 Category: Electronic Voting System ; Style: automated
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

// Define the maximum number of candidates and voters
#define MAX_CANDIDATES 10
#define MAX_VOTERS 100

// Define the data structures for the candidates and voters
typedef struct {
  char name[50];
  int votes;
} Candidate;

typedef struct {
  char name[50];
  int candidate_id;
} Voter;

// Define the global variables for the candidates and voters
Candidate candidates[MAX_CANDIDATES];
Voter voters[MAX_VOTERS];

// Define the function to add a candidate
void add_candidate(char *name) {
  // Find the first empty slot in the candidates array
  int i;
  for (i = 0; i < MAX_CANDIDATES; i++) {
    if (candidates[i].name[0] == '\0') {
      // Found an empty slot, add the candidate
      strcpy(candidates[i].name, name);
      candidates[i].votes = 0;
      break;
    }
  }
}

// Define the function to add a voter
void add_voter(char *name, int candidate_id) {
  // Find the first empty slot in the voters array
  int i;
  for (i = 0; i < MAX_VOTERS; i++) {
    if (voters[i].name[0] == '\0') {
      // Found an empty slot, add the voter
      strcpy(voters[i].name, name);
      voters[i].candidate_id = candidate_id;
      break;
    }
  }
}

// Define the function to print the results of the election
void print_results() {
  // Print the header
  printf("Election Results\n");
  printf("----------------\n");

  // Print the candidates and their votes
  int i;
  for (i = 0; i < MAX_CANDIDATES; i++) {
    if (candidates[i].name[0] != '\0') {
      printf("%s: %d votes\n", candidates[i].name, candidates[i].votes);
    }
  }

  // Find the winner
  int winner_id;
  int max_votes = 0;
  for (i = 0; i < MAX_CANDIDATES; i++) {
    if (candidates[i].votes > max_votes) {
      winner_id = i;
      max_votes = candidates[i].votes;
    }
  }

  // Print the winner
  printf("The winner is: %s\n", candidates[winner_id].name);
}

// Define the main function
int main() {
  // Add the candidates
  add_candidate("Alice");
  add_candidate("Bob");
  add_candidate("Carol");

  // Add the voters
  add_voter("John", 0);
  add_voter("Mary", 1);
  add_voter("Tom", 2);

  // Print the results of the election
  print_results();

  return 0;
}