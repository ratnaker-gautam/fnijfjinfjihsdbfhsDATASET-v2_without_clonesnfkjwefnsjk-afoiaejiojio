//GEMINI-pro DATASET v1.0 Category: Electronic Voting System ; Style: Linus Torvalds
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

// Define the maximum number of candidates and voters
#define MAX_CANDIDATES 10
#define MAX_VOTERS 100

// Define the data structures for candidates and voters
typedef struct candidate {
  char name[100];
  int votes;
} candidate;

typedef struct voter {
  int id;
  int voted;
} voter;

// Define the global variables
candidate candidates[MAX_CANDIDATES];
voter voters[MAX_VOTERS];
int num_candidates;
int num_voters;

// Initialize the electronic voting system
void init_voting_system() {
  // Initialize the candidates
  strcpy(candidates[0].name, "Candidate 1");
  candidates[0].votes = 0;
  strcpy(candidates[1].name, "Candidate 2");
  candidates[1].votes = 0;
  strcpy(candidates[2].name, "Candidate 3");
  candidates[2].votes = 0;

  // Initialize the voters
  for (int i = 0; i < MAX_VOTERS; i++) {
    voters[i].id = i;
    voters[i].voted = 0;
  }

  // Set the number of candidates and voters
  num_candidates = 3;
  num_voters = MAX_VOTERS;
}

// Cast a vote for a candidate
void cast_vote(int voter_id, int candidate_id) {
  // Check if the voter has already voted
  if (voters[voter_id].voted) {
    printf("Error: Voter %d has already voted.\n", voter_id);
    return;
  }

  // Check if the candidate is valid
  if (candidate_id < 0 || candidate_id >= num_candidates) {
    printf("Error: Invalid candidate ID %d.\n", candidate_id);
    return;
  }

  // Increment the candidate's vote count
  candidates[candidate_id].votes++;

  // Mark the voter as having voted
  voters[voter_id].voted = 1;
}

// Get the winner of the election
int get_winner() {
  // Find the candidate with the most votes
  int max_votes = 0;
  int winner_id = -1;
  for (int i = 0; i < num_candidates; i++) {
    if (candidates[i].votes > max_votes) {
      max_votes = candidates[i].votes;
      winner_id = i;
    }
  }

  return winner_id;
}

// Print the results of the election
void print_results() {
  // Get the winner of the election
  int winner_id = get_winner();

  // Print the winner's name
  printf("The winner of the election is: %s\n", candidates[winner_id].name);

  // Print the vote count for each candidate
  for (int i = 0; i < num_candidates; i++) {
    printf("%s: %d votes\n", candidates[i].name, candidates[i].votes);
  }
}

// Main function
int main() {
  // Initialize the electronic voting system
  init_voting_system();

  // Cast some votes
  cast_vote(0, 0);
  cast_vote(1, 1);
  cast_vote(2, 2);

  // Print the results of the election
  print_results();

  return 0;
}