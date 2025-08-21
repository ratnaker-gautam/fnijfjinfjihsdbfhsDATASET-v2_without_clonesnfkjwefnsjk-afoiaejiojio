//Gemma-7B DATASET v1.0 Category: Electronic Voting System ; Style: grateful
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

// Define the number of voters
#define NUM_VOTERS 10

// Define the list of voters
char voter_list[NUM_VOTERS][20];

// Define the list of votes
int vote_list[NUM_VOTERS][5];

// Define the list of candidates
char candidate_list[5][20];

// Define the number of votes for each candidate
int candidate_votes[5] = {0};

// Function to add a voter
void add_voter(char *name) {
  for (int i = 0; i < NUM_VOTERS; i++) {
    if (voter_list[i][0] == '\0') {
      strcpy(voter_list[i], name);
      return;
    }
  }
  printf("Error: Voter list is full.\n");
}

// Function to add a vote
void add_vote(char *voter, int candidate) {
  for (int i = 0; i < NUM_VOTERS; i++) {
    if (strcmp(voter_list[i], voter) == 0) {
      vote_list[i][candidate] = 1;
      candidate_votes[candidate]++;
      return;
    }
  }
  printf("Error: Voter not found.\n");
}

// Function to display the results
void display_results() {
  printf("Election Results:\n");
  for (int i = 0; i < 5; i++) {
    printf("%s: %d votes\n", candidate_list[i], candidate_votes[i]);
  }
  printf("\n");
  printf("Winner: %s\n", candidate_list[0]);
}

int main() {
  // Add voters
  add_voter("John Doe");
  add_voter("Jane Doe");
  add_voter("Bill Smith");

  // Add votes
  add_vote("John Doe", 1);
  add_vote("Jane Doe", 2);
  add_vote("Bill Smith", 3);

  // Display results
  display_results();

  return 0;
}