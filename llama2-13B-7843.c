//LLAMA2-13B DATASET v1.0 Category: Table Game ; Style: funny
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <time.h>

#define WINNING_MESSAGE "YOU WIN! 🎉🎊🎁"
#define LOSING_MESSAGE "YOU LOSE! 😢👺💣"
#define DRAW_MESSAGE "IT'S A DRAW! 😐👌🐔"

// Global variables
int player1_score = 0;
int player2_score = 0;
int turn = 0;

// Function to roll a die
int roll_die() {
  int die_value = rand() % 6 + 1;
  printf("You rolled a %d! 🎲\n", die_value);
  return die_value;
}

// Function to play the game
void play_game() {
  // Player 1 rolls the die
  int player1_roll = roll_die();

  // Player 2 rolls the die
  int player2_roll = roll_die();

  // Determine the winner
  if (player1_roll > player2_roll) {
    player1_score++;
    printf("Player 1 wins this round! 🎉\n");
  } else if (player1_roll < player2_roll) {
    player2_score++;
    printf("Player 2 wins this round! 😈\n");
  } else {
    printf("It's a draw! 😐\n");
  }

  // Print the current score
  printf("Player 1 score: %d\nPlayer 2 score: %d\n", player1_score, player2_score);

  // Determine who goes first in the next round
  if (player1_score > player2_score) {
    turn = 1; // Player 1 goes first
  } else {
    turn = 0; // Player 2 goes first
  }
}

int main() {
  // Set the game to 10 rounds
  int num_rounds = 10;

  // Print the game instructions
  printf("Welcome to the C Table Game! 🎲\n");
  printf("The game will consist of 10 rounds. 👀\n");
  printf("To play, each player will roll a die and add their score to their total. 🎲\n");
  printf("The first player to reach a score of 10 wins the game! 🏆\n");
  printf("Let's get started! 💥\n");

  // Play the game
  for (int i = 0; i < num_rounds; i++) {
    play_game();
  }

  // Print the final scores
  printf("Final scores: Player 1 score: %d\nPlayer 2 score: %d\n", player1_score, player2_score);

  // Determine the winner
  if (player1_score > player2_score) {
    printf(WINNING_MESSAGE);
  } else if (player2_score > player1_score) {
    printf(LOSING_MESSAGE);
  } else {
    printf(DRAW_MESSAGE);
  }

  return 0;
}