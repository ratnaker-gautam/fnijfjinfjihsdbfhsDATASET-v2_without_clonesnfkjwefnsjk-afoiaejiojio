//GEMINI-pro DATASET v1.0 Category: Pac-Man Game Clone ; Style: puzzling
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define SIZE 25

int main() {
  char board[SIZE][SIZE];
  int playerX, playerY;
  int ghosts[4][2];
  int score;
  char input;

  // Initialize the board
  for (int i = 0; i < SIZE; i++) {
    for (int j = 0; j < SIZE; j++) {
      board[i][j] = ' ';
    }
  }

  // Place the player
  playerX = SIZE / 2;
  playerY = SIZE / 2;
  board[playerX][playerY] = 'P';

  // Place the ghosts
  for (int i = 0; i < 4; i++) {
    ghosts[i][0] = rand() % SIZE;
    ghosts[i][1] = rand() % SIZE;
    board[ghosts[i][0]][ghosts[i][1]] = 'G';
  }

  // Place the food
  for (int i = 0; i < SIZE; i++) {
    for (int j = 0; j < SIZE; j++) {
      if (board[i][j] == ' ') {
        board[i][j] = '.';
      }
    }
  }

  // Main game loop
  while (1) {
    // Display the board
    for (int i = 0; i < SIZE; i++) {
      for (int j = 0; j < SIZE; j++) {
        printf("%c", board[i][j]);
      }
      printf("\n");
    }

    // Get the player input
    scanf(" %c", &input);

    // Move the player
    switch (input) {
      case 'w':
        if (board[playerX - 1][playerY] != ' ') {
          playerX--;
        }
        break;
      case 'a':
        if (board[playerX][playerY - 1] != ' ') {
          playerY--;
        }
        break;
      case 's':
        if (board[playerX + 1][playerY] != ' ') {
          playerX++;
        }
        break;
      case 'd':
        if (board[playerX][playerY + 1] != ' ') {
          playerY++;
        }
        break;
    }

    // Move the ghosts
    for (int i = 0; i < 4; i++) {
      // Choose a random direction
      int direction = rand() % 4;

      // Move the ghost
      switch (direction) {
        case 0: // Up
          if (board[ghosts[i][0] - 1][ghosts[i][1]] != ' ') {
            ghosts[i][0]--;
          }
          break;
        case 1: // Left
          if (board[ghosts[i][0]][ghosts[i][1] - 1] != ' ') {
            ghosts[i][1]--;
          }
          break;
        case 2: // Down
          if (board[ghosts[i][0] + 1][ghosts[i][1]] != ' ') {
            ghosts[i][0]++;
          }
          break;
        case 3: // Right
          if (board[ghosts[i][0]][ghosts[i][1] + 1] != ' ') {
            ghosts[i][1]++;
          }
          break;
      }
    }

    // Check if the player has eaten all the food
    int foodCount = 0;
    for (int i = 0; i < SIZE; i++) {
      for (int j = 0; j < SIZE; j++) {
        if (board[i][j] == '.') {
          foodCount++;
        }
      }
    }

    if (foodCount == 0) {
      printf("You win!\n");
      break;
    }

    // Check if the player has been caught by a ghost
    for (int i = 0; i < 4; i++) {
      if (ghosts[i][0] == playerX && ghosts[i][1] == playerY) {
        printf("You lose!\n");
        break;
      }
    }
  }

  return 0;
}