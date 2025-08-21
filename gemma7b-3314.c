//Gemma-7B DATASET v1.0 Category: Electronic Voting System ; Style: lively
#include <stdio.h>
#include <string.h>

// Define the maximum number of voters
#define MAX_VOTERS 100

// Define the maximum number of votes per voter
#define MAX_VOTES 5

// Define the structure of a voter
typedef struct Voter {
  char name[50];
  int votes[MAX_VOTES];
  int is_voted;
} Voter;

// Create an array of voters
Voter voters[MAX_VOTERS];

// Function to add a voter
void add_voter(char *name) {
  for (int i = 0; i < MAX_VOTERS; i++) {
    if (voters[i].is_voted == 0) {
      strcpy(voters[i].name, name);
      voters[i].is_voted = 1;
      return;
    }
  }

  // If no free slots, print an error
  printf("Error: maximum number of voters reached.\n");
}

// Function to cast a vote
void cast_vote(char *name, int vote_choice) {
  for (int i = 0; i < MAX_VOTERS; i++) {
    if (strcmp(voters[i].name, name) == 0 && voters[i].is_voted == 1) {
      voters[i].votes[vote_choice]++;
      return;
    }
  }

  // If voter not found, print an error
  printf("Error: voter not found.\n");
}

// Function to display the results
void display_results() {
  for (int i = 0; i < MAX_VOTERS; i++) {
    if (voters[i].is_voted == 1) {
      printf("%s: %d votes\n", voters[i].name, voters[i].votes[0] + voters[i].votes[1] + voters[i].votes[2] + voters[i].votes[3] + voters[i].votes[4]);
    }
  }

  // Calculate the winner
  int winner = 0;
  for (int i = 0; i < MAX_VOTERS; i++) {
    if (voters[i].votes[0] + voters[i].votes[1] + voters[i].votes[2] + voters[i].votes[3] + voters[i].votes[4] > winner) {
      winner = voters[i].votes[0] + voters[i].votes[1] + voters[i].votes[2] + voters[i].votes[3] + voters[i].votes[4];
    }
  }

  // Print the winner
  printf("The winner is: %s with %d votes.\n", voters[winner].name, winner);
}

int main() {
  // Add voters
  add_voter("John Doe");
  add_voter("Jane Doe");
  add_voter("Bill Smith");

  // Cast votes
  cast_vote("John Doe", 1);
  cast_vote("Jane Doe", 2);
  cast_vote("Bill Smith", 3);

  // Display results
  display_results();

  return 0;
}