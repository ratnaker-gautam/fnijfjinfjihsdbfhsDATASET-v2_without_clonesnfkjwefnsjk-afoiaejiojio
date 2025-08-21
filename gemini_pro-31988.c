//GEMINI-pro DATASET v1.0 Category: Dice Roller ; Style: imaginative
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

// Function to generate a random number between 1 and 6
int rollDice() {
  // Initialize the random number generator
  srand(time(NULL));

  // Roll the dice and return the result
  return (rand() % 6) + 1;
}

// Function to play a game of dice
void playGame() {
  // Initialize the variables
  int player1Score = 0;
  int player2Score = 0;
  int roundNumber = 1;

  // Play the game until one player reaches a score of 100
  while (player1Score < 100 && player2Score < 100) {
    // Roll the dice for player 1
    int player1Roll = rollDice();

    // Add the roll to player 1's score
    player1Score += player1Roll;

    // Roll the dice for player 2
    int player2Roll = rollDice();

    // Add the roll to player 2's score
    player2Score += player2Roll;

    // Print the results of the round
    printf("Round %d: Player 1 rolled a %d and has a score of %d. Player 2 rolled a %d and has a score of %d.\n", roundNumber, player1Roll, player1Score, player2Roll, player2Score);

    // Increment the round number
    roundNumber++;
  }

  // Print the winner of the game
  if (player1Score >= 100) {
    printf("Player 1 wins!\n");
  } else {
    printf("Player 2 wins!\n");
  }
}

// Main function
int main() {
  // Play the game
  playGame();

  return 0;
}