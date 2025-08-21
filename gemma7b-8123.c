//Gemma-7B DATASET v1.0 Category: Electronic Voting System ; Style: accurate
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <time.h>

// Define the number of voters
#define NUM_VOTERS 10

// Define the list of voters
struct voter {
  char name[50];
  int vote;
  int hasVoted;
};

// Create an array of voters
struct voter voters[NUM_VOTERS];

// Function to add a voter
void addVoter(char *name) {
  for (int i = 0; i < NUM_VOTERS; i++) {
    if (voters[i].hasVoted == 0) {
      strcpy(voters[i].name, name);
      voters[i].hasVoted = 1;
      return;
    }
  }

  // If no empty slots, print an error message
  printf("Error: The voter list is full.\n");
}

// Function to vote
void vote(char *name, int vote) {
  for (int i = 0; i < NUM_VOTERS; i++) {
    if (strcmp(voters[i].name, name) == 0 && voters[i].hasVoted == 0) {
      voters[i].vote = vote;
      voters[i].hasVoted = 1;
      return;
    }
  }

  // If the voter is not found, print an error message
  printf("Error: The voter is not found.\n");
}

// Function to display the results
void displayResults() {
  int totalVotes = 0;
  for (int i = 0; i < NUM_VOTERS; i++) {
    totalVotes += voters[i].vote;
  }

  printf("The total number of votes is: %d\n", totalVotes);

  for (int i = 0; i < NUM_VOTERS; i++) {
    printf("%s voted: %d\n", voters[i].name, voters[i].vote);
  }
}

int main() {
  // Add some voters
  addVoter("John Doe");
  addVoter("Jane Doe");
  addVoter("Bob Smith");

  // Vote
  vote("John Doe", 1);
  vote("Jane Doe", 2);
  vote("Bob Smith", 3);

  // Display the results
  displayResults();

  return 0;
}