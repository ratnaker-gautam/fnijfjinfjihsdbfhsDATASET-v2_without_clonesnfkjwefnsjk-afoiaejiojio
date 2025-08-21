//GEMINI-pro DATASET v1.0 Category: Bingo Simulator ; Style: excited
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

// Game constants
#define BOARD_SIZE 5
#define NUM_BALLS 75
#define MIN_NUM 1
#define MAX_NUM 75

// Player's bingo board
int board[BOARD_SIZE][BOARD_SIZE];

// Array of all possible bingo balls
int balls[NUM_BALLS];

// Function to generate a random bingo ball
int generate_ball() {
  // Get a random number between 1 and 75
  int ball = rand() % (MAX_NUM - MIN_NUM + 1) + MIN_NUM;

  // Check if the ball has already been drawn
  for (int i = 0; i < NUM_BALLS; i++) {
    if (balls[i] == ball) {
      return generate_ball();
    }
  }

  // Return the ball
  return ball;
}

// Function to initialize the player's bingo board
void initialize_board() {
  // Generate a random number between 1 and 75 for each cell on the board
  for (int i = 0; i < BOARD_SIZE; i++) {
    for (int j = 0; j < BOARD_SIZE; j++) {
      board[i][j] = rand() % (MAX_NUM - MIN_NUM + 1) + MIN_NUM;
    }
  }
}

// Function to print the player's bingo board
void print_board() {
  // Print the top border of the board
  printf("=============================\n");

  // Print each row of the board
  for (int i = 0; i < BOARD_SIZE; i++) {
    printf("| ");
    for (int j = 0; j < BOARD_SIZE; j++) {
      printf("%2d | ", board[i][j]);
    }
    printf("\n");
  }

  // Print the bottom border of the board
  printf("=============================\n");
}

// Function to check if the player has won bingo
int check_for_win() {
  // Check each row of the board
  for (int i = 0; i < BOARD_SIZE; i++) {
    int count = 0;
    for (int j = 0; j < BOARD_SIZE; j++) {
      if (board[i][j] == 0) {
        count++;
      }
    }
    if (count == BOARD_SIZE) {
      return 1;
    }
  }

  // Check each column of the board
  for (int i = 0; i < BOARD_SIZE; i++) {
    int count = 0;
    for (int j = 0; j < BOARD_SIZE; j++) {
      if (board[j][i] == 0) {
        count++;
      }
    }
    if (count == BOARD_SIZE) {
      return 1;
    }
  }

  // Check each diagonal of the board
  int count = 0;
  for (int i = 0; i < BOARD_SIZE; i++) {
    if (board[i][i] == 0) {
      count++;
    }
  }
  if (count == BOARD_SIZE) {
    return 1;
  }

  count = 0;
  for (int i = 0; i < BOARD_SIZE; i++) {
    if (board[i][BOARD_SIZE - 1 - i] == 0) {
      count++;
    }
  }
  if (count == BOARD_SIZE) {
    return 1;
  }

  // No winning combination found
  return 0;
}

// Main game loop
int main() {
  // Initialize the random number generator
  srand(time(NULL));

  // Initialize the player's bingo board
  initialize_board();

  // Print the player's bingo board
  printf("Your bingo board:\n");
  print_board();

  // Generate bingo balls until the player wins
  int ball;
  int num_balls_drawn = 0;
  while (!check_for_win()) {
    // Generate a random bingo ball
    ball = generate_ball();

    // Mark the ball on the player's bingo board
    for (int i = 0; i < BOARD_SIZE; i++) {
      for (int j = 0; j < BOARD_SIZE; j++) {
        if (board[i][j] == ball) {
          board[i][j] = 0;
        }
      }
    }

    // Print the number of balls that have been drawn
    num_balls_drawn++;
    printf("Ball number %d has been drawn.\n", num_balls_drawn);
    printf("%d balls have been drawn so far.\n", num_balls_drawn);
  }

  // The player has won!
  printf("Congratulations! You won bingo in %d balls!\n", num_balls_drawn);

  return 0;
}