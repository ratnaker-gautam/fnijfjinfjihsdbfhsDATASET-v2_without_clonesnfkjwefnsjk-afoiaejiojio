//GEMINI-pro DATASET v1.0 Category: Dice Roller ; Style: enthusiastic
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

// Function to roll a dice and return the result.
int roll_dice() {
  // Seed the random number generator with the current time.
  srand(time(NULL));

  // Return a random number between 1 and 6.
  return rand() % 6 + 1;
}

// Function to play a dice rolling game.
void play_dice_game() {
  // Initialize the variables.
  int player1_score = 0;
  int player2_score = 0;
  int round = 1;

  // Play the game until one player reaches a score of 100.
  while (player1_score < 100 && player2_score < 100) {
    // Roll the dice for player 1.
    int player1_roll = roll_dice();

    // Increment player 1's score by the value of the roll.
    player1_score += player1_roll;

    // Print the results of the roll.
    printf("Player 1 rolled a %d.\n", player1_roll);
    printf("Player 1's score is now %d.\n", player1_score);

    // Check if player 1 has won.
    if (player1_score >= 100) {
      printf("Player 1 wins!\n");
      return;
    }

    // Roll the dice for player 2.
    int player2_roll = roll_dice();

    // Increment player 2's score by the value of the roll.
    player2_score += player2_roll;

    // Print the results of the roll.
    printf("Player 2 rolled a %d.\n", player2_roll);
    printf("Player 2's score is now %d.\n", player2_score);

    // Check if player 2 has won.
    if (player2_score >= 100) {
      printf("Player 2 wins!\n");
      return;
    }

    // Increment the round number.
    round++;
  }
}

// Main function.
int main() {
  // Play the dice rolling game.
  play_dice_game();

  return 0;
}