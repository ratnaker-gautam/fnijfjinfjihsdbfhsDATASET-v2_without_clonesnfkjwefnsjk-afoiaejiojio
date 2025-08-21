//Gemma-7B DATASET v1.0 Category: Pac-Man Game Clone ; Style: careful
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define BOARD_SIZE 20
#define PAC_MAN_SIZE 5

typedef struct Pacman {
  int x;
  int y;
  int direction;
} Pacman;

Pacman pacman;

void drawBoard(int **board) {
  for (int r = 0; r < BOARD_SIZE; r++) {
    for (int c = 0; c < BOARD_SIZE; c++) {
      printf("%c ", board[r][c] ? '#' : '.');
    }
    printf("\n");
  }
}

void movePacman(int direction) {
  switch (direction) {
    case 0:
      pacman.y--;
      break;
    case 1:
      pacman.x++;
      break;
    case 2:
      pacman.y++;
      break;
    case 3:
      pacman.x--;
      break;
  }
}

int main() {
  int board[BOARD_SIZE][BOARD_SIZE];
  for (int r = 0; r < BOARD_SIZE; r++) {
    for (int c = 0; c < BOARD_SIZE; c++) {
      board[r][c] = 0;
    }
  }

  pacman.x = 5;
  pacman.y = 5;
  pacman.direction = 1;

  drawBoard(board);

  while (1) {
    movePacman(pacman.direction);
    drawBoard(board);

    if (board[pacman.y][pacman.x] == 1) {
      printf("Game Over!\n");
      break;
    }

    if (pacman.x == BOARD_SIZE - 1) {
      pacman.direction = 2;
    } else if (pacman.x == 0) {
      pacman.direction = 3;
    } else if (pacman.y == BOARD_SIZE - 1) {
      pacman.direction = 0;
    } else if (pacman.y == 0) {
      pacman.direction = 1;
    }

    sleep(1);
  }

  return 0;
}