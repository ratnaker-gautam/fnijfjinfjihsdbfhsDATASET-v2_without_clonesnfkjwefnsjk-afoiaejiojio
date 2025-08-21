//GEMINI-pro DATASET v1.0 Category: Electronic Voting System ; Style: relaxed
#include <stdio.h>
#include <stdlib.h>

// Define the candidate names
char *candidates[] = {"Alice", "Bob", "Carol", "Dave", "Eve"};

// Define the number of candidates
#define NUM_CANDIDATES 5

// Define the maximum number of votes
#define MAX_VOTES 100

// Define the data structure for a vote
typedef struct {
  int candidate_id;
  int num_votes;
} Vote;

// Define the data structure for the election results
typedef struct {
  Vote votes[NUM_CANDIDATES];
  int total_votes;
} ElectionResults;

// Function to initialize the election results
void initialize_election_results(ElectionResults *results) {
  for (int i = 0; i < NUM_CANDIDATES; i++) {
    results->votes[i].candidate_id = i;
    results->votes[i].num_votes = 0;
  }
  results->total_votes = 0;
}

// Function to cast a vote
void cast_vote(ElectionResults *results, int candidate_id) {
  results->votes[candidate_id].num_votes++;
  results->total_votes++;
}

// Function to print the election results
void print_election_results(ElectionResults *results) {
  printf("Election Results:\n");
  for (int i = 0; i < NUM_CANDIDATES; i++) {
    printf("%s: %d votes\n", candidates[i], results->votes[i].num_votes);
  }
  printf("Total votes: %d\n", results->total_votes);
}

int main() {
  // Initialize the election results
  ElectionResults results;
  initialize_election_results(&results);

  // Cast some votes
  cast_vote(&results, 0);
  cast_vote(&results, 0);
  cast_vote(&results, 0);
  cast_vote(&results, 1);
  cast_vote(&results, 1);
  cast_vote(&results, 2);
  cast_vote(&results, 2);
  cast_vote(&results, 3);
  cast_vote(&results, 3);
  cast_vote(&results, 4);

  // Print the election results
  print_election_results(&results);

  return 0;
}