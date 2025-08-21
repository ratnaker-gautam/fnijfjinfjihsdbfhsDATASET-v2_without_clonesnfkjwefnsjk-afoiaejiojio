//GEMINI-pro DATASET v1.0 Category: Electronic Voting System ; Style: active
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

// Define the maximum number of candidates and voters
#define MAX_CANDIDATES 10
#define MAX_VOTERS 100

// Define the structure of a candidate
typedef struct {
  int id;
  char name[50];
  int votes;
} Candidate;

// Define the structure of a voter
typedef struct {
  int id;
  char name[50];
  int voted;
} Voter;

// Initialize the candidates and voters
Candidate candidates[MAX_CANDIDATES];
Voter voters[MAX_VOTERS];

// Initialize the number of candidates and voters
int num_candidates = 0;
int num_voters = 0;

// Function to add a candidate
void add_candidate(int id, char *name) {
  if (num_candidates < MAX_CANDIDATES) {
    candidates[num_candidates].id = id;
    strcpy(candidates[num_candidates].name, name);
    candidates[num_candidates].votes = 0;
    num_candidates++;
  } else {
    printf("Error: Maximum number of candidates reached.\n");
  }
}

// Function to add a voter
void add_voter(int id, char *name) {
  if (num_voters < MAX_VOTERS) {
    voters[num_voters].id = id;
    strcpy(voters[num_voters].name, name);
    voters[num_voters].voted = 0;
    num_voters++;
  } else {
    printf("Error: Maximum number of voters reached.\n");
  }
}

// Function to vote for a candidate
void vote(int voter_id, int candidate_id) {
  for (int i = 0; i < num_candidates; i++) {
    if (candidates[i].id == candidate_id) {
      // Increment the vote count for the candidate
      candidates[i].votes++;

      // Mark the voter as having voted
      for (int j = 0; j < num_voters; j++) {
        if (voters[j].id == voter_id) {
          voters[j].voted = 1;
          break;
        }
      }

      break;
    }
  }
}

// Function to print the results of the election
void print_results() {
  // Find the winning candidate
  int winning_candidate_id = -1;
  int max_votes = -1;
  for (int i = 0; i < num_candidates; i++) {
    if (candidates[i].votes > max_votes) {
      winning_candidate_id = candidates[i].id;
      max_votes = candidates[i].votes;
    }
  }

  // Print the name of the winning candidate
  for (int i = 0; i < num_candidates; i++) {
    if (candidates[i].id == winning_candidate_id) {
      printf("The winner of the election is %s.\n", candidates[i].name);
      break;
    }
  }
}

// Main function
int main() {
  // Add candidates
  add_candidate(1, "John Doe");
  add_candidate(2, "Jane Doe");
  add_candidate(3, "Bob Smith");

  // Add voters
  add_voter(1, "Alice");
  add_voter(2, "Bob");
  add_voter(3, "Carol");

  // Simulate voting
  vote(1, 1);
  vote(2, 2);
  vote(3, 3);

  // Print the results of the election
  print_results();

  return 0;
}