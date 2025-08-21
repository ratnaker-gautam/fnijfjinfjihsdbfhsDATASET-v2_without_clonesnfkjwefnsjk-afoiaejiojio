//GEMINI-pro DATASET v1.0 Category: Electronic Voting System ; Style: scientific
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

// Define the maximum number of candidates
#define MAX_CANDIDATES 10

// Define the maximum number of voters
#define MAX_VOTERS 100

// Define the structure of a candidate
typedef struct {
  char name[50];
  int votes;
} candidate;

// Define the structure of a voter
typedef struct {
  int id;
  int voted;
} voter;

// Initialize the candidates
candidate candidates[MAX_CANDIDATES];
int num_candidates = 0;

// Initialize the voters
voter voters[MAX_VOTERS];
int num_voters = 0;

// Get the number of candidates
int get_num_candidates() {
  return num_candidates;
}

// Get the number of voters
int get_num_voters() {
  return num_voters;
}

// Add a candidate
void add_candidate(char *name) {
  if (num_candidates >= MAX_CANDIDATES) {
    printf("Error: Maximum number of candidates reached.\n");
    return;
  }

  strcpy(candidates[num_candidates].name, name);
  candidates[num_candidates].votes = 0;
  num_candidates++;
}

// Add a voter
void add_voter(int id) {
  if (num_voters >= MAX_VOTERS) {
    printf("Error: Maximum number of voters reached.\n");
    return;
  }

  voters[num_voters].id = id;
  voters[num_voters].voted = 0;
  num_voters++;
}

// Get the candidate by name
candidate *get_candidate_by_name(char *name) {
  for (int i = 0; i < num_candidates; i++) {
    if (strcmp(candidates[i].name, name) == 0) {
      return &candidates[i];
    }
  }

  return NULL;
}

// Get the voter by id
voter *get_voter_by_id(int id) {
  for (int i = 0; i < num_voters; i++) {
    if (voters[i].id == id) {
      return &voters[i];
    }
  }

  return NULL;
}

// Vote for a candidate
void vote(int voter_id, char *candidate_name) {
  voter *voter = get_voter_by_id(voter_id);
  if (voter == NULL) {
    printf("Error: Voter not found.\n");
    return;
  }

  if (voter->voted) {
    printf("Error: Voter has already voted.\n");
    return;
  }

  candidate *candidate = get_candidate_by_name(candidate_name);
  if (candidate == NULL) {
    printf("Error: Candidate not found.\n");
    return;
  }

  candidate->votes++;
  voter->voted = 1;
}

// Get the winner
candidate *get_winner() {
  candidate *winner = NULL;
  int max_votes = 0;

  for (int i = 0; i < num_candidates; i++) {
    if (candidates[i].votes > max_votes) {
      winner = &candidates[i];
      max_votes = candidates[i].votes;
    }
  }

  return winner;
}

// Print the results
void print_results() {
  printf("Election Results:\n\n");
  for (int i = 0; i < num_candidates; i++) {
    printf("%s: %d votes\n", candidates[i].name, candidates[i].votes);
  }

  candidate *winner = get_winner();
  printf("\nWinner: %s", winner->name);
}

// Main function
int main() {
  // Add candidates
  add_candidate("Alice");
  add_candidate("Bob");
  add_candidate("Charlie");

  // Add voters
  add_voter(1);
  add_voter(2);
  add_voter(3);

  // Vote
  vote(1, "Alice");
  vote(2, "Bob");
  vote(3, "Charlie");

  // Print the results
  print_results();

  return 0;
}