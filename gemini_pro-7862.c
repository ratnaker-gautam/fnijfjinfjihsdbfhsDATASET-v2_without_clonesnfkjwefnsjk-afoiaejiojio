//GEMINI-pro DATASET v1.0 Category: Electronic Voting System ; Style: dynamic
#include <stdlib.h>
#include <stdio.h>
#include <string.h>

// Define the maximum number of candidates and voters
#define MAX_CANDIDATES 10
#define MAX_VOTERS 100

// Define the data structure for a candidate
typedef struct {
  char name[50];
  int votes;
} candidate;

// Define the data structure for a voter
typedef struct {
  char name[50];
  int voted;
} voter;

// Define the array of candidates
candidate candidates[MAX_CANDIDATES];

// Define the array of voters
voter voters[MAX_VOTERS];

// Define the number of candidates
int num_candidates;

// Define the number of voters
int num_voters;

// Function to initialize the voting system
void init_voting_system() {
  // Set the number of candidates to 0
  num_candidates = 0;

  // Set the number of voters to 0
  num_voters = 0;
}

// Function to add a candidate to the voting system
void add_candidate(char *name) {
  // Check if the number of candidates has reached the maximum
  if (num_candidates >= MAX_CANDIDATES) {
    printf("Error: Maximum number of candidates reached\n");
    return;
  }

  // Copy the candidate's name to the array of candidates
  strcpy(candidates[num_candidates].name, name);

  // Set the candidate's votes to 0
  candidates[num_candidates].votes = 0;

  // Increment the number of candidates
  num_candidates++;
}

// Function to add a voter to the voting system
void add_voter(char *name) {
  // Check if the number of voters has reached the maximum
  if (num_voters >= MAX_VOTERS) {
    printf("Error: Maximum number of voters reached\n");
    return;
  }

  // Copy the voter's name to the array of voters
  strcpy(voters[num_voters].name, name);

  // Set the voter's voted flag to 0
  voters[num_voters].voted = 0;

  // Increment the number of voters
  num_voters++;
}

// Function to vote for a candidate
void vote(char *voter_name, char *candidate_name) {
  // Find the voter in the array of voters
  int voter_index = -1;
  for (int i = 0; i < num_voters; i++) {
    if (strcmp(voters[i].name, voter_name) == 0) {
      voter_index = i;
      break;
    }
  }

  // Check if the voter was found
  if (voter_index == -1) {
    printf("Error: Voter not found\n");
    return;
  }

  // Check if the voter has already voted
  if (voters[voter_index].voted == 1) {
    printf("Error: Voter has already voted\n");
    return;
  }

  // Find the candidate in the array of candidates
  int candidate_index = -1;
  for (int i = 0; i < num_candidates; i++) {
    if (strcmp(candidates[i].name, candidate_name) == 0) {
      candidate_index = i;
      break;
    }
  }

  // Check if the candidate was found
  if (candidate_index == -1) {
    printf("Error: Candidate not found\n");
    return;
  }

  // Increment the candidate's votes
  candidates[candidate_index].votes++;

  // Set the voter's voted flag to 1
  voters[voter_index].voted = 1;
}

// Function to print the results of the election
void print_results() {
  // Print the header
  printf("Election Results:\n\n");

  // Print the candidates and their votes
  for (int i = 0; i < num_candidates; i++) {
    printf("%s: %d votes\n", candidates[i].name, candidates[i].votes);
  }

  // Find the winner
  int winner_index = -1;
  int max_votes = -1;
  for (int i = 0; i < num_candidates; i++) {
    if (candidates[i].votes > max_votes) {
      winner_index = i;
      max_votes = candidates[i].votes;
    }
  }

  // Print the winner
  printf("\nWinner: %s\n", candidates[winner_index].name);
}

// Main function
int main() {
  // Initialize the voting system
  init_voting_system();

  // Add some candidates to the voting system
  add_candidate("Alice");
  add_candidate("Bob");
  add_candidate("Charlie");

  // Add some voters to the voting system
  add_voter("John");
  add_voter("Mary");
  add_voter("Tom");

  // Vote for some candidates
  vote("John", "Alice");
  vote("Mary", "Bob");
  vote("Tom", "Charlie");

  // Print the results of the election
  print_results();

  return 0;
}