//GEMINI-pro DATASET v1.0 Category: Pac-Man Game Clone ; Style: ephemeral
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define WIDTH 28
#define HEIGHT 31

enum {EMPTY, WALL, PACMAN, GHOST};

int board[HEIGHT][WIDTH];

int main() {
  srand(time(NULL));

  // Initialize the board
  for (int i = 0; i < HEIGHT; i++) {
    for (int j = 0; j < WIDTH; j++) {
      board[i][j] = EMPTY;
    }
  }

  // Place the walls
  for (int i = 0; i < HEIGHT; i++) {
    board[i][0] = WALL;
    board[i][WIDTH - 1] = WALL;
  }
  for (int j = 0; j < WIDTH; j++) {
    board[0][j] = WALL;
    board[HEIGHT - 1][j] = WALL;
  }

  // Place Pac-Man
  int pacx = 13;
  int pacy = 15;
  board[pacy][pacx] = PACMAN;

  // Place the ghosts
  int ghostx[4] = {11, 15, 17, 19};
  int ghosty[4] = {11, 15, 17, 19};
  for (int i = 0; i < 4; i++) {
    board[ghosty[i]][ghostx[i]] = GHOST;
  }

  // Game loop
  while (1) {
    // Print the board
    for (int i = 0; i < HEIGHT; i++) {
      for (int j = 0; j < WIDTH; j++) {
        switch (board[i][j]) {
          case EMPTY: printf(" "); break;
          case WALL: printf("#"); break;
          case PACMAN: printf("O"); break;
          case GHOST: printf("G"); break;
        }
      }
      printf("\n");
    }

    // Get input from the user
    char input;
    scanf(" %c", &input);

    // Move Pac-Man
    switch (input) {
      case 'w':
        if (board[pacy - 1][pacx] != WALL) {
          board[pacy][pacx] = EMPTY;
          pacy--;
          board[pacy][pacx] = PACMAN;
        }
        break;
      case 's':
        if (board[pacy + 1][pacx] != WALL) {
          board[pacy][pacx] = EMPTY;
          pacy++;
          board[pacy][pacx] = PACMAN;
        }
        break;
      case 'a':
        if (board[pacy][pacx - 1] != WALL) {
          board[pacy][pacx] = EMPTY;
          pacx--;
          board[pacy][pacx] = PACMAN;
        }
        break;
      case 'd':
        if (board[pacy][pacx + 1] != WALL) {
          board[pacy][pacx] = EMPTY;
          pacx++;
          board[pacy][pacx] = PACMAN;
        }
        break;
    }

    // Move the ghosts
    for (int i = 0; i < 4; i++) {
      int dx = rand() % 3 - 1;
      int dy = rand() % 3 - 1;
      if (board[ghosty[i] + dy][ghostx[i] + dx] != WALL) {
        board[ghosty[i]][ghostx[i]] = EMPTY;
        ghosty[i] += dy;
        ghostx[i] += dx;
        board[ghosty[i]][ghostx[i]] = GHOST;
      }
    }

    // Check for collisions
    for (int i = 0; i < 4; i++) {
      if (ghostx[i] == pacx && ghosty[i] == pacy) {
        printf("Game over!\n");
        return 0;
      }
    }
  }

  return 0;
}