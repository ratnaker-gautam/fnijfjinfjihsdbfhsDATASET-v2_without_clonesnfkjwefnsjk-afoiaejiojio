//Gemma-7B DATASET v1.0 Category: Electronic Voting System ; Style: Romeo and Juliet
#include <stdio.h>
#include <stdlib.h>

// Define the two teams
#define RED 1
#define BLUE 2

// Define the number of votes
#define NUM_VOTES 100

// Create an array to store the votes
int votes[NUM_VOTES] = {0};

// Function to add a vote to the array
void addVote(int team) {
  votes[team]++;
}

// Function to get the winner
int getWinner() {
  int redVotes = votes[RED];
  int blueVotes = votes[BLUE];

  if (redVotes > blueVotes) {
    return RED;
  } else if (blueVotes > redVotes) {
    return BLUE;
  } else {
    return 0;
  }
}

int main() {
  // Simulate the voting
  addVote(RED);
  addVote(BLUE);
  addVote(RED);
  addVote(BLUE);
  addVote(RED);
  addVote(BLUE);

  // Get the winner
  int winner = getWinner();

  // Print the winner
  if (winner == RED) {
    printf("Red wins!\n");
  } else if (winner == BLUE) {
    printf("Blue wins!\n");
  } else {
    printf("No winner.\n");
  }

  return 0;
}