//GEMINI-pro DATASET v1.0 Category: Bingo Simulator ; Style: Sherlock Holmes
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

// Sherlock Holmes' Bingo Simulator

// Define the bingo card size
#define CARD_SIZE 5

// Define the number of players
#define NUM_PLAYERS 4

// Define the maximum number of balls to draw
#define MAX_BALLS 75

// Define the bingo card
int card[CARD_SIZE][CARD_SIZE];

// Define the player's marks
int marks[NUM_PLAYERS][CARD_SIZE][CARD_SIZE];

// Define the balls drawn
int balls[MAX_BALLS];

// Function to initialize the bingo card
void init_card() {
  // Seed the random number generator
  srand(time(NULL));

  // Generate a random number for each cell in the card
  for (int i = 0; i < CARD_SIZE; i++) {
    for (int j = 0; j < CARD_SIZE; j++) {
      card[i][j] = rand() % 75 + 1;
    }
  }
}

// Function to print the bingo card
void print_card() {
  // Print the top of the card
  printf("  B  I  N  G  O\n");

  // Print the rows of the card
  for (int i = 0; i < CARD_SIZE; i++) {
    printf("| ");
    for (int j = 0; j < CARD_SIZE; j++) {
      printf("%2d ", card[i][j]);
    }
    printf("|\n");
  }
}

// Function to initialize the player's marks
void init_marks() {
  // Initialize all marks to 0
  for (int i = 0; i < NUM_PLAYERS; i++) {
    for (int j = 0; j < CARD_SIZE; j++) {
      for (int k = 0; k < CARD_SIZE; k++) {
        marks[i][j][k] = 0;
      }
    }
  }
}

// Function to mark a player's card
void mark_card(int player, int number) {
  // Find the number on the player's card
  for (int i = 0; i < CARD_SIZE; i++) {
    for (int j = 0; j < CARD_SIZE; j++) {
      if (card[i][j] == number) {
        // Mark the number
        marks[player][i][j] = 1;
      }
    }
  }
}

// Function to check if a player has won
int check_win(int player) {
  // Check for a horizontal win
  for (int i = 0; i < CARD_SIZE; i++) {
    int count = 0;
    for (int j = 0; j < CARD_SIZE; j++) {
      if (marks[player][i][j] == 1) {
        count++;
      }
    }
    if (count == CARD_SIZE) {
      return 1;
    }
  }

  // Check for a vertical win
  for (int j = 0; j < CARD_SIZE; j++) {
    int count = 0;
    for (int i = 0; i < CARD_SIZE; i++) {
      if (marks[player][i][j] == 1) {
        count++;
      }
    }
    if (count == CARD_SIZE) {
      return 1;
    }
  }

  // Check for a diagonal win
  int count = 0;
  for (int i = 0; i < CARD_SIZE; i++) {
    if (marks[player][i][i] == 1) {
      count++;
    }
  }
  if (count == CARD_SIZE) {
    return 1;
  }

  count = 0;
  for (int i = 0; i < CARD_SIZE; i++) {
    if (marks[player][i][CARD_SIZE - i - 1] == 1) {
      count++;
    }
  }
  if (count == CARD_SIZE) {
    return 1;
  }

  // No win
  return 0;
}

// Function to draw a ball
int draw_ball() {
  // Generate a random number between 1 and 75
  int ball = rand() % 75 + 1;

  // Check if the ball has already been drawn
  for (int i = 0; i < MAX_BALLS; i++) {
    if (balls[i] == ball) {
      return draw_ball();
    }
  }

  // Add the ball to the list of drawn balls
  balls[MAX_BALLS] = ball;

  // Return the ball
  return ball;
}

// Function to play the game
void play_game() {
  // Initialize the game
  init_card();
  init_marks();

  // Draw balls until someone wins
  int ball_count = 0;
  int winner = -1;
  while (winner == -1) {
    // Draw a ball
    int ball = draw_ball();
    ball_count++;

    // Print the ball
    printf("Ball %d: %d\n", ball_count, ball);

    // Mark the players' cards
    for (int i = 0; i < NUM_PLAYERS; i++) {
      mark_card(i, ball);
    }

    // Check if anyone has won
    for (int i = 0; i < NUM_PLAYERS; i++) {
      if (check_win(i)) {
        winner = i;
        break;
      }
    }
  }

  // Announce the winner
  printf("Player %d wins!\n", winner + 1);
}

// Main function
int main() {
  // Play the game
  play_game();

  return 0;
}