//GEMINI-pro DATASET v1.0 Category: Electronic Voting System ; Style: secure
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <time.h>

// Define the maximum number of candidates and voters
#define MAX_CANDIDATES 10
#define MAX_VOTERS 100

// Define the structure of a candidate
typedef struct {
  char name[50];
  int votes;
} candidate;

// Define the structure of a voter
typedef struct {
  char name[50];
  int has_voted;
} voter;

// Declare the array of candidates and voters
candidate candidates[MAX_CANDIDATES];
voter voters[MAX_VOTERS];

// Declare the number of candidates and voters
int num_candidates;
int num_voters;

// Declare the current date and time
time_t t;
struct tm *tm;

// Initialize the electronic voting system
void init_voting_system() {
  // Set the number of candidates and voters to 0
  num_candidates = 0;
  num_voters = 0;

  // Get the current date and time
  t = time(NULL);
  tm = localtime(&t);
}

// Add a candidate to the system
void add_candidate(char *name) {
  // Check if the number of candidates has reached the maximum
  if (num_candidates == MAX_CANDIDATES) {
    printf("Error: Maximum number of candidates reached\n");
    return;
  }

  // Add the candidate to the array
  strcpy(candidates[num_candidates].name, name);
  candidates[num_candidates].votes = 0;

  // Increment the number of candidates
  num_candidates++;
}

// Add a voter to the system
void add_voter(char *name) {
  // Check if the number of voters has reached the maximum
  if (num_voters == MAX_VOTERS) {
    printf("Error: Maximum number of voters reached\n");
    return;
  }

  // Add the voter to the array
  strcpy(voters[num_voters].name, name);
  voters[num_voters].has_voted = 0;

  // Increment the number of voters
  num_voters++;
}

// Cast a vote for a candidate
void cast_vote(char *voter_name, char *candidate_name) {
  // Check if the voter has already voted
  for (int i = 0; i < num_voters; i++) {
    if (strcmp(voters[i].name, voter_name) == 0) {
      if (voters[i].has_voted) {
        printf("Error: %s has already voted\n", voter_name);
        return;
      }

      // Mark the voter as having voted
      voters[i].has_voted = 1;
    }
  }

  // Check if the candidate exists
  int candidate_index = -1;
  for (int i = 0; i < num_candidates; i++) {
    if (strcmp(candidates[i].name, candidate_name) == 0) {
      candidate_index = i;
      break;
    }
  }

  if (candidate_index == -1) {
    printf("Error: Candidate %s does not exist\n", candidate_name);
    return;
  }

  // Increment the number of votes for the candidate
  candidates[candidate_index].votes++;
}

// Get the results of the election
void get_results() {
  // Find the candidate with the most votes
  int max_votes = 0;
  int winner_index = -1;
  for (int i = 0; i < num_candidates; i++) {
    if (candidates[i].votes > max_votes) {
      max_votes = candidates[i].votes;
      winner_index = i;
    }
  }

  // Print the results
  printf("Election results:\n");
  for (int i = 0; i < num_candidates; i++) {
    printf("%s: %d votes\n", candidates[i].name, candidates[i].votes);
  }

  if (winner_index != -1) {
    printf("Winner: %s\n", candidates[winner_index].name);
  }
}

// Main function
int main() {
  // Initialize the electronic voting system
  init_voting_system();

  // Add some candidates
  add_candidate("John Doe");
  add_candidate("Jane Doe");
  add_candidate("Bob Smith");

  // Add some voters
  add_voter("Alice");
  add_voter("Bob");
  add_voter("Carol");

  // Cast some votes
  cast_vote("Alice", "John Doe");
  cast_vote("Bob", "Jane Doe");
  cast_vote("Carol", "Bob Smith");

  // Get the results of the election
  get_results();

  return 0;
}