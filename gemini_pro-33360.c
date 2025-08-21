//GEMINI-pro DATASET v1.0 Category: Table Game ; Style: grateful
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

// Global variables
int player1_score = 0;
int player2_score = 0;
int round = 1;
int turn = 1;
int die1, die2;

// Function prototypes
void roll_dice(void);
void display_scores(void);
void check_winner(void);

// Main function
int main() {
  // Seed the random number generator
  srand(time(NULL));

  // Play the game
  while (player1_score < 100 && player2_score < 100) {
    // Roll the dice
    roll_dice();

    // Display the scores
    display_scores();

    // Check for a winner
    check_winner();

    // Increment the round and turn
    round++;
    turn = 3 - turn;
  }

  // Display the winner
  printf("Congratulations to player %d for winning the game!\n", turn);

  return 0;
}

// Function to roll the dice
void roll_dice() {
  // Roll die 1
  die1 = rand() % 6 + 1;

  // Roll die 2
  die2 = rand() % 6 + 1;

  // Add the dice rolls to the player's score
  if (turn == 1) {
    player1_score += die1 + die2;
  } else {
    player2_score += die1 + die2;
  }
}

// Function to display the scores
void display_scores() {
  printf("Round %d:\n", round);
  printf("Player 1 score: %d\n", player1_score);
  printf("Player 2 score: %d\n", player2_score);
}

// Function to check for a winner
void check_winner() {
  if (player1_score >= 100) {
    turn = 1;
  } else if (player2_score >= 100) {
    turn = 2;
  }
}