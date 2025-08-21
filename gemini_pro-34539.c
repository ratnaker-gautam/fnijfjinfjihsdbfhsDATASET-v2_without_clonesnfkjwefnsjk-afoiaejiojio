//GEMINI-pro DATASET v1.0 Category: Electronic Voting System ; Style: Ada Lovelace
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
} Candidate;

// Define the structure of a voter
typedef struct {
  char name[50];
  int voted;
} Voter;

// Define the array of candidates
Candidate candidates[MAX_CANDIDATES];

// Define the array of voters
Voter voters[MAX_VOTERS];

// Define the number of candidates
int num_candidates;

// Define the number of voters
int num_voters;

// Define the current voter
int current_voter;

// Function to initialize the voting system
void initialize_voting_system() {
  // Set the number of candidates to 0
  num_candidates = 0;

  // Set the number of voters to 0
  num_voters = 0;

  // Set the current voter to -1
  current_voter = -1;
}

// Function to add a candidate to the voting system
void add_candidate(char *name) {
  // Check if the number of candidates has reached the maximum
  if (num_candidates >= MAX_CANDIDATES) {
    printf("Error: The maximum number of candidates has been reached.\n");
    return;
  }

  // Copy the name of the candidate to the array of candidates
  strcpy(candidates[num_candidates].name, name);

  // Set the number of votes for the candidate to 0
  candidates[num_candidates].votes = 0;

  // Increment the number of candidates
  num_candidates++;
}

// Function to add a voter to the voting system
void add_voter(char *name) {
  // Check if the number of voters has reached the maximum
  if (num_voters >= MAX_VOTERS) {
    printf("Error: The maximum number of voters has been reached.\n");
    return;
  }

  // Copy the name of the voter to the array of voters
  strcpy(voters[num_voters].name, name);

  // Set the voted flag for the voter to 0
  voters[num_voters].voted = 0;

  // Increment the number of voters
  num_voters++;
}

// Function to get the index of a candidate by name
int get_candidate_index(char *name) {
  for (int i = 0; i < num_candidates; i++) {
    if (strcmp(candidates[i].name, name) == 0) {
      return i;
    }
  }

  return -1;
}

// Function to get the index of a voter by name
int get_voter_index(char *name) {
  for (int i = 0; i < num_voters; i++) {
    if (strcmp(voters[i].name, name) == 0) {
      return i;
    }
  }

  return -1;
}

// Function to cast a vote
void cast_vote(char *candidate_name) {
  // Get the index of the candidate
  int candidate_index = get_candidate_index(candidate_name);

  // Check if the candidate is valid
  if (candidate_index == -1) {
    printf("Error: Invalid candidate.\n");
    return;
  }

  // Check if the voter has already voted
  if (voters[current_voter].voted == 1) {
    printf("Error: You have already voted.\n");
    return;
  }

  // Increment the number of votes for the candidate
  candidates[candidate_index].votes++;

  // Set the voted flag for the voter to 1
  voters[current_voter].voted = 1;
}

// Function to print the results of the election
void print_results() {
  // Print the header
  printf("Election Results:\n");

  // Print the name of each candidate and the number of votes they received
  for (int i = 0; i < num_candidates; i++) {
    printf("%s: %d votes\n", candidates[i].name, candidates[i].votes);
  }

  // Print the name of the winner
  int max_votes = 0;
  char *winner_name = NULL;
  for (int i = 0; i < num_candidates; i++) {
    if (candidates[i].votes > max_votes) {
      max_votes = candidates[i].votes;
      winner_name = candidates[i].name;
    }
  }
  printf("Winner: %s\n", winner_name);
}

// Function to run the voting system
void run_voting_system() {
  // Initialize the voting system
  initialize_voting_system();

  // Add some candidates to the voting system
  add_candidate("Ada Lovelace");
  add_candidate("Charles Babbage");
  add_candidate("Grace Hopper");
  add_candidate("Alan Turing");

  // Add some voters to the voting system
  add_voter("Alice");
  add_voter("Bob");
  add_voter("Carol");
  add_voter("Dave");

  // Set the current voter
  current_voter = 0;

  // Cast some votes
  cast_vote("Ada Lovelace");
  cast_vote("Charles Babbage");
  cast_vote("Grace Hopper");
  cast_vote("Grace Hopper");

  // Print the results of the election
  print_results();
}

int main() {
  // Run the voting system
  run_voting_system();

  return 0;
}