//Gemma-7B DATASET v1.0 Category: Tic Tac Toe AI ; Style: Linus Torvalds
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define BOARD_SIZE 3

typedef struct Node {
  int x, y;
  struct Node* next;
} Node;

int main() {
  Node* head = NULL;
  int board[BOARD_SIZE][BOARD_SIZE] = {{0, 0, 0}, {0, 0, 0}, {0, 0, 0}};
  int player = 1;
  int move_made = 0;

  // Seed the random number generator
  srand(time(NULL));

  // Loop until the game is over
  while (!move_made) {
    // Get the move
    int move_x = rand() % BOARD_SIZE;
    int move_y = rand() % BOARD_SIZE;

    // Check if the move is valid
    if (board[move_x][move_y] == 0) {
      // Make the move
      board[move_x][move_y] = player;

      // Update the move_made flag
      move_made = 1;

      // Print the board
      for (int i = 0; i < BOARD_SIZE; i++) {
        for (int j = 0; j < BOARD_SIZE; j++) {
          printf("%d ", board[i][j]);
        }
        printf("\n");
      }

      // Switch the player
      player = (player == 1) ? 2 : 1;
    }
  }

  // Print the winner
  printf("The winner is: %d", player);

  return 0;
}