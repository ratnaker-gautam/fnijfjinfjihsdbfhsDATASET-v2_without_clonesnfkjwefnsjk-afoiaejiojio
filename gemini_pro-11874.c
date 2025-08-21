//GEMINI-pro DATASET v1.0 Category: Electronic Voting System ; Style: scientific
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

// Define the maximum number of candidates and voters
#define MAX_CANDIDATES 10
#define MAX_VOTERS 100

// Define the structure of a candidate
typedef struct {
  char name[50];
  int votes;
} Candidate;

// Define the structure of a voter
typedef struct {
  char name[50];
  int voted;
} Voter;

// Define the structure of the election
typedef struct {
  Candidate candidates[MAX_CANDIDATES];
  Voter voters[MAX_VOTERS];
  int num_candidates;
  int num_voters;
} Election;

// Function to initialize the election
void init_election(Election *election) {
  // Set the number of candidates and voters to 0
  election->num_candidates = 0;
  election->num_voters = 0;
}

// Function to add a candidate to the election
void add_candidate(Election *election, char *name) {
  // Check if the number of candidates has reached the maximum
  if (election->num_candidates == MAX_CANDIDATES) {
    printf("Error: Maximum number of candidates reached\n");
    return;
  }

  // Copy the candidate's name to the election
  strcpy(election->candidates[election->num_candidates].name, name);

  // Set the candidate's votes to 0
  election->candidates[election->num_candidates].votes = 0;

  // Increment the number of candidates
  election->num_candidates++;
}

// Function to add a voter to the election
void add_voter(Election *election, char *name) {
  // Check if the number of voters has reached the maximum
  if (election->num_voters == MAX_VOTERS) {
    printf("Error: Maximum number of voters reached\n");
    return;
  }

  // Copy the voter's name to the election
  strcpy(election->voters[election->num_voters].name, name);

  // Set the voter's voted flag to 0
  election->voters[election->num_voters].voted = 0;

  // Increment the number of voters
  election->num_voters++;
}

// Function to vote for a candidate
void vote(Election *election, char *voter_name, char *candidate_name) {
  // Find the voter in the election
  int voter_index = -1;
  for (int i = 0; i < election->num_voters; i++) {
    if (strcmp(election->voters[i].name, voter_name) == 0) {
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
  if (election->voters[voter_index].voted == 1) {
    printf("Error: Voter has already voted\n");
    return;
  }

  // Find the candidate in the election
  int candidate_index = -1;
  for (int i = 0; i < election->num_candidates; i++) {
    if (strcmp(election->candidates[i].name, candidate_name) == 0) {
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
  election->candidates[candidate_index].votes++;

  // Set the voter's voted flag to 1
  election->voters[voter_index].voted = 1;
}

// Function to print the results of the election
void print_results(Election *election) {
  // Print the name of each candidate and their number of votes
  printf("Election Results:\n");
  for (int i = 0; i < election->num_candidates; i++) {
    printf("%s: %d votes\n", election->candidates[i].name, election->candidates[i].votes);
  }

  // Find the winner of the election
  int winner_index = -1;
  int max_votes = -1;
  for (int i = 0; i < election->num_candidates; i++) {
    if (election->candidates[i].votes > max_votes) {
      winner_index = i;
      max_votes = election->candidates[i].votes;
    }
  }

  // Print the name of the winner
  printf("Winner: %s\n", election->candidates[winner_index].name);
}

// Main function
int main() {
  // Initialize the election
  Election election;
  init_election(&election);

  // Add candidates to the election
  add_candidate(&election, "John Smith");
  add_candidate(&election, "Jane Doe");
  add_candidate(&election, "Bob Jones");

  // Add voters to the election
  add_voter(&election, "Alice");
  add_voter(&election, "Bob");
  add_voter(&election, "Charlie");

  // Vote for candidates
  vote(&election, "Alice", "John Smith");
  vote(&election, "Bob", "Jane Doe");
  vote(&election, "Charlie", "Bob Jones");

  // Print the results of the election
  print_results(&election);

  return 0;
}