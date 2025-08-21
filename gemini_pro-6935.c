//GEMINI-pro DATASET v1.0 Category: Electronic Voting System ; Style: brave
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

// Define the maximum number of candidates and voters
#define MAX_CANDIDATES 10
#define MAX_VOTERS 100

// Define the data structure for a candidate
typedef struct {
  char name[50];
  int votes;
} candidate_t;

// Define the data structure for a voter
typedef struct {
  char name[50];
  int has_voted;
} voter_t;

// Define the data structure for the election
typedef struct {
  candidate_t candidates[MAX_CANDIDATES];
  voter_t voters[MAX_VOTERS];
  int num_candidates;
  int num_voters;
} election_t;

// Declare the election
election_t election;

// Initialize the election
void init_election() {
  // Initialize the candidates
  strcpy(election.candidates[0].name, "Alice");
  election.candidates[0].votes = 0;
  strcpy(election.candidates[1].name, "Bob");
  election.candidates[1].votes = 0;
  strcpy(election.candidates[2].name, "Charlie");
  election.candidates[2].votes = 0;

  // Initialize the voters
  for (int i = 0; i < MAX_VOTERS; i++) {
    strcpy(election.voters[i].name, "");
    election.voters[i].has_voted = 0;
  }

  // Set the number of candidates and voters
  election.num_candidates = 3;
  election.num_voters = 0;
}

// Register a voter
void register_voter(char *name) {
  // Check if the voter is already registered
  for (int i = 0; i < election.num_voters; i++) {
    if (strcmp(election.voters[i].name, name) == 0) {
      printf("Error: Voter %s is already registered.\n", name);
      return;
    }
  }

  // Register the voter
  strcpy(election.voters[election.num_voters].name, name);
  election.voters[election.num_voters].has_voted = 0;

  // Increment the number of voters
  election.num_voters++;
}

// Cast a vote
void cast_vote(char *name, int candidate_index) {
  // Check if the voter has already voted
  for (int i = 0; i < election.num_voters; i++) {
    if (strcmp(election.voters[i].name, name) == 0 && election.voters[i].has_voted == 1) {
      printf("Error: Voter %s has already voted.\n", name);
      return;
    }
  }

  // Check if the candidate index is valid
  if (candidate_index < 0 || candidate_index >= election.num_candidates) {
    printf("Error: Invalid candidate index.\n");
    return;
  }

  // Cast the vote
  election.candidates[candidate_index].votes++;

  // Mark the voter as having voted
  for (int i = 0; i < election.num_voters; i++) {
    if (strcmp(election.voters[i].name, name) == 0) {
      election.voters[i].has_voted = 1;
      break;
    }
  }
}

// Get the winner of the election
char *get_winner() {
  // Find the candidate with the most votes
  int max_votes = 0;
  int winner_index = -1;
  for (int i = 0; i < election.num_candidates; i++) {
    if (election.candidates[i].votes > max_votes) {
      max_votes = election.candidates[i].votes;
      winner_index = i;
    }
  }

  // Return the name of the winner
  return election.candidates[winner_index].name;
}

// Print the election results
void print_results() {
  printf("Election Results:\n");
  for (int i = 0; i < election.num_candidates; i++) {
    printf("%s: %d votes\n", election.candidates[i].name, election.candidates[i].votes);
  }
  printf("Winner: %s\n", get_winner());
}

// Main function
int main() {
  // Initialize the election
  init_election();

  // Register some voters
  register_voter("Alice");
  register_voter("Bob");
  register_voter("Charlie");

  // Cast some votes
  cast_vote("Alice", 0);
  cast_vote("Bob", 1);
  cast_vote("Charlie", 2);

  // Print the election results
  print_results();

  return 0;
}