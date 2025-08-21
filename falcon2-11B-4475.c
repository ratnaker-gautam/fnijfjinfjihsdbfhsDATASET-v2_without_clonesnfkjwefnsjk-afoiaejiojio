//Falcon2-11B DATASET v1.0 Category: Bingo Simulator ; Style: Linus Torvalds
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

// Define the size of the bingo board
#define BOARD_SIZE 5

// Define the numbers used in the game
const char* numbers[] = {
  "1", "2", "3", "4", "5",
  "6", "7", "8", "9", "10",
  "11", "12", "13", "14", "15",
  "16", "17", "18", "19", "20"
};

int main(int argc, char* argv[]) {
  // Initialize the bingo board
  int board[BOARD_SIZE][BOARD_SIZE] = {0};

  // Print the initial board state
  printf("Initial board state:\n");
  for (int i = 0; i < BOARD_SIZE; i++) {
    for (int j = 0; j < BOARD_SIZE; j++) {
      printf("%d ", board[i][j]);
    }
    printf("\n");
  }

  // Generate a random number to start the game
  srand(time(NULL));
  int randomNumber = rand() % 20 + 1;

  // Print the random number
  printf("Random number: %d\n", randomNumber);

  // Mark the random number on the board
  for (int i = 0; i < BOARD_SIZE; i++) {
    for (int j = 0; j < BOARD_SIZE; j++) {
      if (board[i][j] == randomNumber) {
        board[i][j] = 0;
        printf("Bingo!\n");
        return 0;
      }
    }
  }

  // Print the final board state
  printf("Final board state:\n");
  for (int i = 0; i < BOARD_SIZE; i++) {
    for (int j = 0; j < BOARD_SIZE; j++) {
      printf("%d ", board[i][j]);
    }
    printf("\n");
  }

  return 0;
}