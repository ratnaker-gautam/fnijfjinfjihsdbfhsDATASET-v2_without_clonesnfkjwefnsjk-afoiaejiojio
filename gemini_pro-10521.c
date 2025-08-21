//GEMINI-pro DATASET v1.0 Category: Electronic Voting System ; Style: Donald Knuth
// A Knuthian Electronic Voting System

#include <stdio.h>
#include <stdlib.h>
#include <string.h>

// Structure to represent a candidate
typedef struct candidate {
  char *name;
  int votes;
} candidate;

// Structure to represent a voter
typedef struct voter {
  char *name;
  int voted;
} voter;

// Array of candidates
candidate candidates[100];

// Array of voters
voter voters[100];

// Number of candidates
int num_candidates;

// Number of voters
int num_voters;

// Function to add a candidate
void add_candidate(char *name) {
  candidates[num_candidates].name = name;
  candidates[num_candidates].votes = 0;
  num_candidates++;
}

// Function to add a voter
void add_voter(char *name) {
  voters[num_voters].name = name;
  voters[num_voters].voted = 0;
  num_voters++;
}

// Function to vote for a candidate
void vote(char *voter_name, char *candidate_name) {
  int i, j;

  // Find the voter
  for (i = 0; i < num_voters; i++) {
    if (strcmp(voters[i].name, voter_name) == 0) {
      break;
    }
  }

  // Find the candidate
  for (j = 0; j < num_candidates; j++) {
    if (strcmp(candidates[j].name, candidate_name) == 0) {
      break;
    }
  }

  // Increment the candidate's vote count
  candidates[j].votes++;

  // Mark the voter as having voted
  voters[i].voted = 1;
}

// Function to print the results
void print_results() {
  int i;

  // Print the candidate's names and votes
  for (i = 0; i < num_candidates; i++) {
    printf("%s: %d votes\n", candidates[i].name, candidates[i].votes);
  }
}

// Main function
int main() {
  // Initialize the system
  num_candidates = 0;
  num_voters = 0;

  // Add candidates
  add_candidate("Alice");
  add_candidate("Bob");
  add_candidate("Carol");

  // Add voters
  add_voter("Eve");
  add_voter("Frank");
  add_voter("George");

  // Vote
  vote("Eve", "Alice");
  vote("Frank", "Bob");
  vote("George", "Carol");

  // Print the results
  print_results();

  return 0;
}