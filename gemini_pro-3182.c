//GEMINI-pro DATASET v1.0 Category: Electronic Voting System ; Style: visionary
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <time.h>
#include <math.h>

// Define the maximum number of candidates and voters
#define MAX_CANDIDATES 10
#define MAX_VOTERS 100

// Define the data structures for the candidates and voters
typedef struct {
  char name[50];
  int votes;
} Candidate;

typedef struct {
  char name[50];
  int candidate_id;
} Voter;

// Declare the arrays to store the candidates and voters
Candidate candidates[MAX_CANDIDATES];
Voter voters[MAX_VOTERS];

// Declare the function prototypes
void print_candidates();
void print_voters();
void cast_vote();
void count_votes();
void print_results();

// Define the main function
int main() {
  // Initialize the candidates and voters
  for (int i = 0; i < MAX_CANDIDATES; i++) {
    strcpy(candidates[i].name, "");
    candidates[i].votes = 0;
  }

  for (int i = 0; i < MAX_VOTERS; i++) {
    strcpy(voters[i].name, "");
    voters[i].candidate_id = -1;
  }

  // Print the welcome message
  printf("Welcome to the Electronic Voting System!\n");

  // Print the list of candidates
  print_candidates();

  // Print the list of voters
  print_voters();

  // Cast the votes
  cast_vote();

  // Count the votes
  count_votes();

  // Print the results
  print_results();

  return 0;
}

// Define the function to print the list of candidates
void print_candidates() {
  printf("List of Candidates:\n");
  for (int i = 0; i < MAX_CANDIDATES; i++) {
    if (strcmp(candidates[i].name, "") != 0) {
      printf("%d. %s\n", i + 1, candidates[i].name);
    }
  }
}

// Define the function to print the list of voters
void print_voters() {
  printf("List of Voters:\n");
  for (int i = 0; i < MAX_VOTERS; i++) {
    if (strcmp(voters[i].name, "") != 0) {
      printf("%d. %s\n", i + 1, voters[i].name);
    }
  }
}

// Define the function to cast the votes
void cast_vote() {
  int voter_id;
  int candidate_id;

  printf("Enter your voter ID: ");
  scanf("%d", &voter_id);

  printf("Enter the candidate ID of your choice: ");
  scanf("%d", &candidate_id);

  voters[voter_id - 1].candidate_id = candidate_id;

  printf("Vote cast successfully!\n");
}

// Define the function to count the votes
void count_votes() {
  for (int i = 0; i < MAX_CANDIDATES; i++) {
    candidates[i].votes = 0;
  }

  for (int i = 0; i < MAX_VOTERS; i++) {
    if (voters[i].candidate_id != -1) {
      candidates[voters[i].candidate_id - 1].votes++;
    }
  }
}

// Define the function to print the results
void print_results() {
  int winner_id = -1;
  int max_votes = -1;

  for (int i = 0; i < MAX_CANDIDATES; i++) {
    if (candidates[i].votes > max_votes) {
      winner_id = i;
      max_votes = candidates[i].votes;
    }
  }

  printf("The winner is: %s\n", candidates[winner_id].name);
}